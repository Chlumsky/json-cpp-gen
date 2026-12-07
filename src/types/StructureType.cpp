
#include "StructureType.h"

#include <cassert>
#include <set>
#include "OptionalContainerType.h"
#include "../ParserGenerator.h"
#include "../SerializerGenerator.h"

class StructureType::ParserSwitchTreeCaseGenerator : public ParserGenerator::SwitchTreeCaseGenerator {

public:
    inline ParserSwitchTreeCaseGenerator(const StructureType *parent, const Generator::AliasedNames &aliasedNames, std::vector<bool> &optionalMembers) : parent(parent), aliasedNames(aliasedNames), optionalMembers(optionalMembers), i(0) { }
    virtual std::string operator()(ParserGenerator *parserGenerator, const std::string &caseLabel, const StringType *valueType, const char *value, int knownMinLength, const std::string &indent) override;

private:
    const StructureType *parent;
    const Generator::AliasedNames &aliasedNames;
    std::vector<bool> &optionalMembers;
    int i;

};

static std::string hexUint32(unsigned long x) {
    char buffer[] = "0x00000000";
    char *c = buffer+sizeof(buffer)-1;
    for (int i = 0; i < 8; ++i, x >>= 4)
        *--c = "0123456789abcdef"[x&0x0f];
    return std::string(buffer);
}

std::string StructureType::ParserSwitchTreeCaseGenerator::operator()(ParserGenerator *parserGenerator, const std::string &caseLabel, const StringType *valueType, const char *value, int, const std::string &indent) {
    const std::string &memberName = Generator::cppName(aliasedNames, caseLabel);
    const Type *memberType = parent->findMember(memberName);
    if (memberType->name().substance() == TypeName::VIRTUAL)
        parserGenerator->resolveVirtualTypename(memberType, parent, memberName);
    std::string body;
    body += indent+"if ("+valueType->generateEqualsStringLiteral(indent+"\t", value, Generator::stringLiteral(caseLabel).c_str())+") {\n";
    if (parserGenerator->settings().checkMissingKeys || parserGenerator->settings().checkRepeatingKeys) {
        std::string checkBits = "doneKeys["+std::to_string(i/32)+"]";
        std::string checkMask = hexUint32(1ul<<(i%32));
        if (parserGenerator->settings().checkRepeatingKeys) {
            body += indent+"\tif ("+checkBits+"&"+checkMask+")\n";
            body += indent+"\t\t"+parserGenerator->generateErrorStatement(ParserGenerator::Error::REPEATED_KEY)+";\n";
        }
        body += indent+"\t"+checkBits+" |= "+checkMask+";\n";
        if (parserGenerator->settings().checkMissingKeys)
            optionalMembers.push_back(!!memberType->optionalContainerType());
        ++i;
    }
    if (parserGenerator->settings().noThrow) {
        body += indent+"\tif (Error error = "+parserGenerator->generateParserFunctionCall(memberType, "value."+memberName)+")\n";
        body += indent+"\t\treturn error;\n";
    } else {
        body += indent+"\t"+parserGenerator->generateParserFunctionCall(memberType, "value."+memberName)+";\n";
    }
    body += indent+"\tcontinue;\n";
    body += indent+"}\n";
    return body;
}

StructureType::StructureType(const std::string &name, TypeName::Substance nameSubstance) : DirectType(TypeName(name, nameSubstance)) { }

StructureType::StructureType(std::string &&name, TypeName::Substance nameSubstance) : DirectType(TypeName((std::string &&) name, nameSubstance)) { }

std::string StructureType::generateParserFunctionBody(ParserGenerator *generator, const std::string &indent) const {
    std::string body;
    std::vector<bool> optionalMembers;
    body += indent+"if (!matchSymbol('{'))\n";
    body += indent+"\t"+generator->generateErrorStatement(ParserGenerator::Error::TYPE_MISMATCH)+";\n";
    // Only structures can be recursive, so limiting their nesting depth prevents stack overflow.
    // Each level consumes one unit of the budget. It is not restored on error since parsing ends.
    if (generator->settings().recursionDepthLimit >= 0) {
        generator->addFeature(ParserGenerator::FEATURE_RECURSION_DEPTH);
        body += indent+"if (!recursionBudget--)\n";
        body += indent+"\t"+generator->generateErrorStatement(ParserGenerator::Error::RECURSION_DEPTH_EXCEEDED)+";\n";
    }
    if ((generator->settings().checkMissingKeys || generator->settings().checkRepeatingKeys) && !orderedMembers.empty())
        body += indent+"unsigned long doneKeys["+std::to_string((orderedMembers.size()+31)/32)+"] = { };\n";
    if (generator->settings().strictSyntaxCheck)
        body += indent+"int separatorCheck = -1;\n";
    body += indent+"for (; !matchSymbol('}'); "+(generator->settings().strictSyntaxCheck ? "separatorCheck = " : "")+"matchSymbol(',')) {\n";
    if (generator->settings().strictSyntaxCheck) {
        body += indent+"\tif (!separatorCheck)\n";
        body += indent+"\t\t"+generator->generateErrorStatement(ParserGenerator::Error::JSON_SYNTAX_ERROR)+";\n";
    }
    body += generator->generateValueParse(generator->stringType(), ParserGenerator::COMMON_STRING_BUFFER, indent+"\t");
    body += indent+"\tif (!matchSymbol(':'))\n";
    body += indent+"\t\t"+generator->generateErrorStatement(ParserGenerator::Error::JSON_SYNTAX_ERROR)+";\n";
    if (!orderedMembers.empty()) {
        std::vector<std::string> labels;
        Generator::AliasedNames aliasedNames;
        labels.reserve(orderedMembers.size());
        for (const Member &member : orderedMembers) {
            labels.push_back(generator->jsonName(this, member.name, member.origin));
            if (labels.back() != member.name)
                aliasedNames.emplace_back(labels.back(), member.name);
        }
        Generator::checkJsonNameCollisions(this, aliasedNames, labels);
        ParserSwitchTreeCaseGenerator switchTreeCaseGenerator(this, aliasedNames, optionalMembers);
        body += generator->generateSwitchTree(&switchTreeCaseGenerator, StringSwitchTree::build(labels.data(), labels.size()).get(), generator->stringType(), ParserGenerator::COMMON_STRING_BUFFER, indent+"\t");
    }
    if (generator->settings().ignoreExtraKeys) {
        if (generator->settings().noThrow) {
            body += indent+"\tif (Error error = skipValue())\n";
            body += indent+"\t\treturn error;\n";
        } else
            body += indent+"\tskipValue();\n";
    } else
        body += indent+"\t"+generator->generateErrorStatement(ParserGenerator::Error::UNKNOWN_KEY)+";\n";
    body += indent+"}\n";
    if (generator->settings().strictSyntaxCheck) {
        body += indent+"if (separatorCheck == 1)\n";
        body += indent+"\t"+generator->generateErrorStatement(ParserGenerator::Error::JSON_SYNTAX_ERROR)+";\n";
    }
    if (generator->settings().checkMissingKeys && !orderedMembers.empty()) {
        { // Consider optional members done
            size_t i = 0, group = 0;
            while (i < optionalMembers.size()) {
                unsigned long optionalMask = 0ul;
                for (int j = 0; j < 32 && i < optionalMembers.size(); ++j, ++i) {
                    if (optionalMembers[i])
                        optionalMask |= 1ul<<j;
                }
                if (optionalMask)
                    body += indent+"doneKeys["+std::to_string(group)+"] |= "+hexUint32(optionalMask)+";\n";
                ++group;
            }
        }
        size_t groups = (orderedMembers.size()+31)/32;
        body += indent+"if (!(";
        for (size_t i = 0; i < groups-1; ++i)
            body += "doneKeys["+std::to_string(i)+"] == 0xffffffff && ";
        body += "doneKeys["+std::to_string(groups-1)+"] == "+hexUint32(~(orderedMembers.size()%32 ? ~0ul<<(orderedMembers.size()%32) : 0ul))+"))\n";
        body += indent+"\t"+generator->generateErrorStatement(ParserGenerator::Error::MISSING_KEY)+";\n";
    }
    if (generator->settings().recursionDepthLimit >= 0)
        body += indent+"++recursionBudget;\n";
    return body;
}

std::string StructureType::generateSerializerFunctionBody(SerializerGenerator *generator, const std::string &indent) const {
    if (orderedMembers.empty())
        return indent+generator->stringType()->generateAppendStringLiteral(indent, SerializerGenerator::OUTPUT_STRING, "\"{}\"")+";\n";
    std::vector<std::string> jsonNames;
    Generator::AliasedNames aliasedNames;
    jsonNames.reserve(orderedMembers.size());
    for (const Member &member : orderedMembers) {
        jsonNames.push_back(generator->jsonName(this, member.name, member.origin));
        if (jsonNames.back() != member.name)
            aliasedNames.emplace_back(jsonNames.back(), member.name);
    }
    Generator::checkJsonNameCollisions(this, aliasedNames, jsonNames);
    std::string body;
    bool first = true;
    bool maybeFirst = false;
    for (size_t i = 0; i < orderedMembers.size(); ++i) {
        const Member &member = orderedMembers[i];
        if (member.type->name().substance() == TypeName::VIRTUAL)
            generator->resolveVirtualTypename(member.type, this, member.name);
        const OptionalContainerType *optionalMemberType = nullptr;
        if (generator->settings().skipEmptyFields)
            optionalMemberType = member.type->optionalContainerType();
        std::string memberSerialization;
        std::string subIndent = indent;
        if (optionalMemberType) {
            if (first) {
                body += indent+"bool prev = false;\n";
                body += indent+generator->stringType()->generateAppendChar(indent, SerializerGenerator::OUTPUT_STRING, "'{'")+";\n";
                maybeFirst = true;
            }
            body += indent+"if ("+optionalMemberType->generateHasValue(indent+"\t", ("value."+member.name).c_str())+") {\n";
            subIndent += "\t";
            memberSerialization = generator->generateValueSerialization(optionalMemberType->elementType(), optionalMemberType->generateGetValue(subIndent+"\t", ("value."+member.name).c_str()), subIndent);
        } else
            memberSerialization = generator->generateValueSerialization(member.type, "value."+member.name, subIndent);
        if (maybeFirst && !first)
            body += subIndent+"if (prev) { "+generator->stringType()->generateAppendChar(subIndent+"\t", SerializerGenerator::OUTPUT_STRING, "','")+"; }\n";
        std::string appendedLiteral = Generator::stringLiteral((maybeFirst ? "" : first ? "{" : ",")+generator->jsonString(jsonNames[i])+":");
        body += subIndent+generator->stringType()->generateAppendStringLiteral(subIndent, SerializerGenerator::OUTPUT_STRING, appendedLiteral.c_str())+";\n";
        body += memberSerialization;
        if (optionalMemberType) {
            if (maybeFirst)
                body += subIndent+"prev = true;\n";
            body += indent+"}\n";
        } else
            maybeFirst = false;
        first = false;
    }
    body += indent+generator->stringType()->generateAppendChar(indent, SerializerGenerator::OUTPUT_STRING, "'}'")+";\n";
    return body;
}

bool StructureType::isIncomplete() const {
    return !complete;
}

StructureType *StructureType::incompleteStructureType() {
    return complete ? nullptr : this;
}

void StructureType::inheritFrom(const Type *baseType) {
    baseTypes.push_back(baseType);
}

bool StructureType::absorb(const StructureType *other) {
    if (other) {
        for (const Member &member : other->orderedMembers) {
            if (!addMember(member.type, member.name))
                return false;
        }
    }
    return true;
}

bool StructureType::addMember(const Type *type, const std::string &name) {
    assert(!complete);
    std::map<std::string, const Type *>::iterator it = members.find(name);
    if (it != members.end())
        return false;
    members.insert(it, std::make_pair(name, type));
    orderedMembers.emplace_back(type, name, this);
    return true;
}

void StructureType::completeMembers() {
    complete = true;
}

const Type *StructureType::findMember(const std::string &name) const {
    std::map<std::string, const Type *>::const_iterator it = members.find(name);
    if (it != members.end())
        return it->second;
    return nullptr;
}

int StructureType::compile(TemplateInstanceCache *instanceCache) {
    bool membersFinal = unresolvedBaseTypeIndex == baseTypes.size();
    for (Member &member : orderedMembers) {
        if (member.type->isIncomplete())
            membersFinal = false;
        else {
            const Type *actualMemberType = member.type->actualType(instanceCache);
            if (actualMemberType != member.type) {
                membersFinal = false;
                member.type = actualMemberType;
            }
        }
    }
    if (membersFinal)
        return 0;
    for (size_t i = unresolvedBaseTypeIndex; i < baseTypes.size(); ++i) {
        if (const StructureType *baseStructType = baseTypes[i]->structureType()) {
            if (baseStructType->unresolvedBaseTypeIndex < baseStructType->baseTypes.size())
                return BASE_DEPENDENCY_FLAG;
        }
    }
    // Find members inherited from more than one base
    if (baseTypes.size()-unresolvedBaseTypeIndex > 1) {
        std::set<std::string> baseMembers;
        for (size_t i = unresolvedBaseTypeIndex; i < baseTypes.size(); ++i) {
            if (const StructureType *baseStructType = baseTypes[i]->structureType()) {
                for (const Member &baseMember : baseStructType->orderedMembers) {
                    size_t namespaceEnd = baseMember.name.find_last_of(':');
                    std::string unqualifiedName = namespaceEnd == std::string::npos ? baseMember.name : baseMember.name.substr(namespaceEnd+1);
                    if (!baseMembers.insert(unqualifiedName).second)
                        members.insert(std::make_pair(unqualifiedName, baseMember.type));
                }
            }
        }
    }
    // Add members of base types
    std::vector<Member> fullOrderedMembers;
    for (size_t i = unresolvedBaseTypeIndex; i < baseTypes.size(); ++i) {
        if (const StructureType *baseStructType = baseTypes[i]->structureType()) {
            for (const Member &baseMember : baseStructType->orderedMembers) {
                if (!baseMember.type->isIncomplete()) {
                    const Type *actualBaseMemberType = baseMember.type->actualType(instanceCache);
                    if (findMember(baseMember.name)) {  // member shadowing
                        if (baseMember.name.find_last_of(':') == std::string::npos) // skip if already inherited from common base
                            fullOrderedMembers.emplace_back(actualBaseMemberType, baseStructType->name().body()+"::"+baseMember.name, baseMember.origin);
                    } else
                        fullOrderedMembers.push_back(baseMember);
                }
            }
        }
    }
    // Remove incomplete members
    for (Member &member : orderedMembers) {
        if (!member.type->isIncomplete())
            fullOrderedMembers.push_back(std::move(member));
    }
    members.clear();
    for (const Member &member : fullOrderedMembers)
        members.insert(std::make_pair(member.name, member.type));
    orderedMembers = std::move(fullOrderedMembers);
    unresolvedBaseTypeIndex = baseTypes.size();
    return CHANGE_FLAG;
}

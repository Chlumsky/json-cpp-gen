
#include "EnumType.h"

#include <cassert>
#include "../ParserGenerator.h"
#include "../SerializerGenerator.h"

class EnumType::ParserSwitchTreeCaseGenerator : public ParserGenerator::SwitchTreeCaseGenerator {

public:
    inline ParserSwitchTreeCaseGenerator(const EnumType *parent, const Generator::AliasedNames &aliasedNames);
    virtual std::string operator()(ParserGenerator *parserGenerator, const std::string &caseLabel, const StringType *valueType, const char *value, int knownMinLength, const std::string &indent) override;

private:
    const EnumType *parent;
    const Generator::AliasedNames &aliasedNames;

};

EnumType::ParserSwitchTreeCaseGenerator::ParserSwitchTreeCaseGenerator(const EnumType *parent, const Generator::AliasedNames &aliasedNames) : parent(parent), aliasedNames(aliasedNames) { }

std::string EnumType::ParserSwitchTreeCaseGenerator::operator()(ParserGenerator *parserGenerator, const std::string &caseLabel, const StringType *valueType, const char *value, int, const std::string &indent) {
    std::string body;
    body += indent+"if ("+valueType->generateEqualsStringLiteral(indent+"\t", value, Generator::stringLiteral(caseLabel).c_str())+") {\n";
    body += indent+"\tvalue = "+Generator::safeName(parent->valuePrefix+Generator::cppName(aliasedNames, caseLabel))+";\n";
    body += indent+"\treturn"+(parserGenerator->settings().noThrow ? " Error::OK" : "")+";\n";
    body += indent+"}\n";
    return body;
}

EnumType::EnumType(bool enumClass, const std::string &enumNamespace, const std::string &name, TypeName::Substance nameSubstance) :
    DirectType(TypeName(name, nameSubstance)),
    enumClass(enumClass),
    valuePrefix(enumClass && nameSubstance == TypeName::ACTUAL ? this->name().body()+"::" : enumNamespace)
{ }

EnumType::EnumType(bool enumClass, const std::string &enumNamespace, std::string &&name, TypeName::Substance nameSubstance) :
    DirectType(TypeName((std::string &&) name, nameSubstance)),
    enumClass(enumClass),
    valuePrefix(enumClass && nameSubstance == TypeName::ACTUAL ? this->name().body()+"::" : enumNamespace)
{ }

std::string EnumType::generateParserFunctionBody(ParserGenerator *generator, const std::string &indent) const {
    std::string body;
    if (values.empty())
        return indent+generator->generateErrorStatement(ParserGenerator::Error::UNKNOWN_ENUM_VALUE)+";\n";
    std::vector<std::string> labels;
    Generator::AliasedNames aliasedNames;
    labels.reserve(values.size());
    for (const std::string &enumValue : values) {
        labels.push_back(generator->jsonName(this, enumValue));
        if (labels.back() != enumValue)
            aliasedNames.emplace_back(labels.back(), enumValue);
    }
    Generator::checkJsonNameCollisions(this, aliasedNames, labels);
    body += generator->generateValueParse(generator->stringType(), ParserGenerator::COMMON_STRING_BUFFER, indent);
    ParserSwitchTreeCaseGenerator switchTreeCaseGenerator(this, aliasedNames);
    body += generator->generateSwitchTree(&switchTreeCaseGenerator, StringSwitchTree::build(labels.data(), labels.size()).get(), generator->stringType(), ParserGenerator::COMMON_STRING_BUFFER, indent);
    body += indent+generator->generateErrorStatement(ParserGenerator::Error::UNKNOWN_ENUM_VALUE)+";";
    return body;
}

std::string EnumType::generateSerializerFunctionBody(SerializerGenerator *generator, const std::string &indent) const {
    std::vector<std::string> jsonNames;
    Generator::AliasedNames aliasedNames;
    jsonNames.reserve(values.size());
    for (const std::string &enumValue : values) {
        jsonNames.push_back(generator->jsonName(this, enumValue));
        if (jsonNames.back() != enumValue)
            aliasedNames.emplace_back(jsonNames.back(), enumValue);
    }
    Generator::checkJsonNameCollisions(this, aliasedNames, jsonNames);
    std::string body;
    body += indent+"switch (value) {\n";
    for (size_t i = 0; i < values.size(); ++i)
        body += indent+"\tcase "+Generator::safeName(valuePrefix+values[i])+": "+generator->stringType()->generateAppendStringLiteral(indent+"\t\t", SerializerGenerator::OUTPUT_STRING, Generator::stringLiteral(generator->jsonString(jsonNames[i])).c_str())+"; break;\n";
    body += indent+"\tdefault:\n";
    body += indent+"\t\t"+generator->generateErrorStatement(SerializerGenerator::Error::UNKNOWN_ENUM_VALUE)+";\n";
    body += indent+"}\n";
    return body;
}

bool EnumType::isIncomplete() const {
    return !complete;
}

EnumType *EnumType::incompleteEnumType() {
    return complete ? nullptr : this;
}

void EnumType::addValue(const std::string &value) {
    assert(!complete);
    values.push_back(value);
}

void EnumType::completeValues() {
    complete = true;
}

const std::vector<std::string> &EnumType::getValues() const {
    return values;
}

bool EnumType::isEnumClass() const {
    return enumClass;
}

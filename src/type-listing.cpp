
#include "type-listing.h"

#include <set>
#include <vector>
#include "types/StructureType.h"
#include "types/EnumType.h"
#include "types/StaticArrayType.h"
#include "Generator.h"

namespace {

class TypeLister {

public:
    explicit TypeLister(const std::map<std::string, std::string> &nameAliases) : nameAliases(nameAliases) { }

    // Collects named types first, so that types declared as typedef of unnamed type are listed under that name
    void collect(const Namespace &ns) {
        if (!visitedNamespaces.insert(&ns).second)
            return;
        std::string prefix = ns.fullName().stringPrefix();
        for (const std::map<std::string, SymbolPtr>::value_type &symbol : ns.localSymbols()) {
            if (!symbol.second)
                continue;
            if (const Type *type = symbol.second->type.get()) {
                const Type *listedType = type->structureType();
                if (!listedType)
                    listedType = type->enumType();
                if (listedType && !listedType->isIncomplete() && names.find(listedType) == names.end()) {
                    names[listedType] = listedType->name().substance() == TypeName::VIRTUAL ? prefix+symbol.first : listedType->name().body();
                    collectedTypes.push_back(listedType);
                }
            }
            if (symbol.second->ns)
                collect(*symbol.second->ns);
        }
    }

    TypeListing list() {
        for (const Type *type : collectedTypes) {
            if (const StructureType *structType = type->structureType())
                listStructure(structType);
            else if (const EnumType *enumType = type->enumType())
                listEnum(enumType);
        }
        return (TypeListing &&) listing;
    }

private:
    const std::map<std::string, std::string> &nameAliases;
    std::set<const Namespace *> visitedNamespaces;
    std::vector<const Type *> collectedTypes;
    std::map<const Type *, std::string> names;
    std::set<const Type *> listedTypes;
    TypeListing listing;

    std::string typeName(const Type *type) const {
        const Type *listedType = type->structureType();
        if (!listedType)
            listedType = type->enumType();
        if (listedType) {
            std::map<const Type *, std::string>::const_iterator it = names.find(listedType);
            if (it != names.end())
                return it->second;
        }
        return type->name().fullName();
    }

    void listStructure(const StructureType *structType) {
        if (!listedTypes.insert(structType).second)
            return;
        TypeListing::Structure structure;
        structure.name = names[structType];
        for (const Type *baseType : structType->listBaseTypes())
            structure.bases.push_back(typeName(baseType));
        std::vector<const Type *> unnamedMemberTypes;
        for (const StructureType::Member &member : structType->listMembers()) {
            TypeListing::Member listedMember;
            listedMember.name = member.name;
            listedMember.jsonName = Generator::jsonName(nameAliases, structType, member.name, member.origin);
            if (member.type->name().substance() == TypeName::VIRTUAL) {
                // Unnamed structure or enumeration, possibly as element of static array - named by the declaring member, e.g. decltype(Parent::member[0])
                const StructureType *origin = member.origin ? member.origin : structType;
                size_t qualifierEnd = member.name.find_last_of(':');
                std::string expression = names[origin]+"::"+(qualifierEnd == std::string::npos ? member.name : member.name.substr(qualifierEnd+1));
                const Type *elementType = member.type;
                while (const StaticArrayType *arrayType = dynamic_cast<const StaticArrayType *>(elementType)) {
                    elementType = arrayType->elementType();
                    expression += "[0]";
                }
                std::string &elementTypeName = names[elementType];
                if (elementTypeName.empty())
                    elementTypeName = "decltype("+expression+")";
                listedMember.type = elementTypeName+member.type->name().suffix();
                unnamedMemberTypes.push_back(elementType);
            } else
                listedMember.type = typeName(member.type);
            structure.members.push_back((TypeListing::Member &&) listedMember);
        }
        listing.structures.push_back((TypeListing::Structure &&) structure);
        for (const Type *unnamedType : unnamedMemberTypes) {
            if (const StructureType *unnamedStructType = unnamedType->structureType())
                listStructure(unnamedStructType);
            else if (const EnumType *unnamedEnumType = unnamedType->enumType())
                listEnum(unnamedEnumType);
        }
    }

    void listEnum(const EnumType *enumType) {
        if (!listedTypes.insert(enumType).second)
            return;
        TypeListing::Enum listedEnum;
        listedEnum.name = names[enumType];
        for (const std::string &value : enumType->getValues()) {
            TypeListing::EnumValue listedValue;
            listedValue.name = value;
            listedValue.jsonName = Generator::jsonName(nameAliases, enumType, value);
            listedEnum.values.push_back((TypeListing::EnumValue &&) listedValue);
        }
        listing.enums.push_back((TypeListing::Enum &&) listedEnum);
    }

};

}

TypeListing listTypes(const Namespace &rootNamespace, const std::map<std::string, std::string> &nameAliases) {
    TypeLister lister(nameAliases);
    lister.collect(rootNamespace);
    return lister.list();
}

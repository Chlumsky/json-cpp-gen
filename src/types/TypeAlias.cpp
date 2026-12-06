
#include "TypeAlias.h"

TypeAlias::TypeAlias(const std::string &name) : Type(TypeName(name)), type(nullptr), resolving(false) { }

TypeAlias::TypeAlias(std::string &&name) : Type(TypeName((std::string &&) name)), type(nullptr), resolving(false) { }

TypeAlias::TypeAlias(const std::string &name, const Type *type) : Type(TypeName(name)), type(type), resolving(false) { }

TypeAlias::TypeAlias(std::string &&name, const Type *type) : Type(TypeName((std::string &&) name)), type(type), resolving(false) { }

std::string TypeAlias::generateParserFunctionBody(ParserGenerator *generator, const std::string &indent) const {
    return type ? type->generateParserFunctionBody(generator, indent) : std::string();
}

std::string TypeAlias::generateSerializerFunctionBody(SerializerGenerator *generator, const std::string &indent) const {
    return type ? type->generateSerializerFunctionBody(generator, indent) : std::string();
}

bool TypeAlias::isIncomplete() const {
    if (!type)
        return true;
    if (resolving)
        return false;
    resolving = true;
    bool incomplete = type->isIncomplete();
    resolving = false;
    return incomplete;
}

const Type *TypeAlias::actualType(TemplateInstanceCache *instanceCache) const {
    if (!type)
        return nullptr;
    if (resolving)
        return this;
    resolving = true;
    const Type *actual = type->actualType(instanceCache);
    resolving = false;
    return actual;
}

const StringType *TypeAlias::stringType() const {
    return type ? type->stringType() : nullptr;
}

const OptionalContainerType *TypeAlias::optionalContainerType() const {
    return type ? type->optionalContainerType() : nullptr;
}

const StructureType *TypeAlias::structureType() const {
    return type ? type->structureType() : nullptr;
}

const EnumType *TypeAlias::enumType() const {
    return type ? type->enumType() : nullptr;
}

bool TypeAlias::isFinalized() const {
    return !!type;
}

bool TypeAlias::finalize(const Type *type) {
    // Detect alias cycle
    class CanaryType : public Type {
    public:
        inline CanaryType() : Type(TypeName()) { }
        inline virtual std::string generateParserFunctionBody(ParserGenerator *, const std::string &) const override { return std::string(); }
        inline virtual std::string generateSerializerFunctionBody(SerializerGenerator *, const std::string &) const override { return std::string(); }
    } cycleCanary;
    this->type = &cycleCanary;
    if (type->actualType(nullptr) == &cycleCanary) {
        this->type = nullptr;
        return false;
    }
    this->type = type;
    return true;
}


#pragma once

#include "../Configuration.h"
#include "ContainerType.h"

template <typename... T>
class ObjectContainerTypeBase : public ContainerType<T...> {

public:
    virtual const Type *keyType() const = 0;
    virtual std::string generateParserFunctionBody(ParserGenerator *generator, const std::string &indent) const override;
    virtual std::string generateSerializerFunctionBody(SerializerGenerator *generator, const std::string &indent) const override;
    std::string generateClear(const std::string &indent, const char *subject) const;
    std::string generateRefByKey(const std::string &indent, const char *subject, const char *keyName) const;
    std::string generateIterateElements(const std::string &indent, const char *subject, const char *iteratorName, const char *endIteratorName, const char *keyName, const char *elementName, const char *body) const;

protected:
    inline ObjectContainerTypeBase(const ContainerTemplate<T...> *containerTemplate, const Type *elementType, T... templateArgs) : ContainerType<T...>(containerTemplate, elementType, templateArgs...) { }

    virtual const ObjectContainerAPI &api() const = 0;

};

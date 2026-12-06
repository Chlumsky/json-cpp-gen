
#include "ObjectMapContainerType.h"

#include "../container-templates/ObjectMapContainerTemplate.h"

ObjectMapContainerType::ObjectMapContainerType(const ObjectMapContainerTemplate *containerTemplate, const Type *elementType, const Type *keyType) : ObjectContainerTypeBase(containerTemplate, elementType, keyType) { }

const ObjectMapContainerTemplate *ObjectMapContainerType::objectMapContainerTemplate() const {
    return static_cast<const ObjectMapContainerTemplate *>(containerTemplate);
}

const Type *ObjectMapContainerType::keyType() const {
    return std::get<0>(templateArgs);
}

bool ObjectMapContainerType::isIncomplete() const {
    return keyType()->isIncomplete() || elemType->isIncomplete();
}

const ObjectContainerAPI &ObjectMapContainerType::api() const {
    return objectMapContainerTemplate()->api();
}

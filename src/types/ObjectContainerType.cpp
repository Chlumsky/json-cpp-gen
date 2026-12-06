
#include "ObjectContainerType.h"

#include "../container-templates/ObjectContainerTemplate.h"

ObjectContainerType::ObjectContainerType(const ObjectContainerTemplate *containerTemplate, const Type *elementType) : ObjectContainerTypeBase(containerTemplate, elementType) { }

const ObjectContainerTemplate *ObjectContainerType::objectContainerTemplate() const {
    return static_cast<const ObjectContainerTemplate *>(containerTemplate);
}

const Type *ObjectContainerType::keyType() const {
    return objectContainerTemplate()->keyType();
}

const ObjectContainerAPI &ObjectContainerType::api() const {
    return objectContainerTemplate()->api();
}

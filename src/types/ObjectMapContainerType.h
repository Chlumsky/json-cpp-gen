
#pragma once

#include "ObjectContainerTypeBase.h"

class ObjectMapContainerTemplate;

class ObjectMapContainerType : public ObjectContainerTypeBase<const Type *> {

public:
    ObjectMapContainerType(const ObjectMapContainerTemplate *containerTemplate, const Type *elementType, const Type *keyType);
    const ObjectMapContainerTemplate *objectMapContainerTemplate() const;
    virtual const Type *keyType() const override;
    virtual bool isIncomplete() const override;

protected:
    virtual const ObjectContainerAPI &api() const override;

};

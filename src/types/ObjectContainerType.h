
#pragma once

#include "ObjectContainerTypeBase.h"

class ObjectContainerTemplate;

class ObjectContainerType : public ObjectContainerTypeBase<> {

public:
    ObjectContainerType(const ObjectContainerTemplate *containerTemplate, const Type *elementType);
    const ObjectContainerTemplate *objectContainerTemplate() const;
    virtual const Type *keyType() const override;

protected:
    virtual const ObjectContainerAPI &api() const override;

};

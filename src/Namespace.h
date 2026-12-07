
#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include "Type.h"
#include "QualifiedName.h"
#include "Symbol.h"

class Namespace {

public:
    enum Root {
        ROOT
    };

    Namespace(Root);
    Namespace(const UnqualifiedName &name, Namespace *parentNamespace);
    void inheritFrom(Namespace *baseNamespace);
    void usingNamespace(QualifiedName &&usingNamespaceName);
    const std::vector<QualifiedName> &usingNamespaces() const;
    QualifiedName fullName() const;
    Namespace *parentNamespace();
    bool makeLocalAlias(const UnqualifiedName &name, const SymbolPtr &originalSymbol);
    SymbolPtr findLocalSymbol(const UnqualifiedName &name) const;
    SymbolPtr requireLocalSymbol(const UnqualifiedName &name);
    SymbolPtr establishSymbol(QualifiedName::Ref name, bool establishNamespace = false);
    SymbolPtr establishNamespace(QualifiedName::Ref name);
    SymbolPtr findSymbol(QualifiedName::Ref name, bool localOnly) const;
    int compileTypes(TemplateInstanceCache *templateInstanceCache, int stopMask = 0, const Type **stoppingType = nullptr);
    inline const std::map<std::string, SymbolPtr> &localSymbols() const { return symbols; }

    std::string dump(int indent = 0) const;

private:
    UnqualifiedName name;
    Namespace *parent;
    std::vector<Namespace *> inheritedNamespaces;
    std::map<std::string, SymbolPtr> symbols;
    std::vector<QualifiedName> usingNamespaceNames;

    bool inheritsRecursively(const Namespace *ns) const;
    SymbolPtr findSymbol(QualifiedName::Ref name, int fallbackFlags) const;

};

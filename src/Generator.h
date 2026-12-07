
#pragma once

#include <string>
#include <vector>
#include <set>
#include <map>
#include "Type.h"
#include "types/StringType.h"
#include "TypeSet.h"
#include "Configuration.h"

// A code generator - prototype of ParserGenerator & SerializerGenerator.
class Generator {

public:
    /// Pairs of JSON and C++ names within a single type that are changed by name aliases
    typedef std::vector<std::pair<std::string, std::string> > AliasedNames;

    struct JsonNameCollisionError {
        const Type *parentType;
        std::pair<std::string, std::string> aliasedName;

        inline JsonNameCollisionError(const Type *parentType, const std::pair<std::string, std::string> &aliasedName) : parentType(parentType), aliasedName(aliasedName) { }
    };

    Generator(const std::string &className, const StringType *stringType, const Settings &settings, const std::map<std::string, std::string> &nameAliases);
    void addTypeInclude(const std::string &includeAddress);
    void addFeature(unsigned featureBit);
    void resolveVirtualTypename(const Type *type, const Type *parentType, const std::string &memberName);
    inline const StringType *stringType() const { return mStringType; }
    inline const Settings &settings() const { return mSettings; }
    std::string jsonName(const Type *parentType, const std::string &name, const Type *origin = nullptr) const;

    static std::string jsonName(const std::map<std::string, std::string> &nameAliases, const Type *parentType, const std::string &name, const Type *origin = nullptr);
    static const std::string &cppName(const AliasedNames &aliasedNames, const std::string &jsonName);
    static std::string safeName(const std::string &name);
    static std::string charLiteral(char c);
    static std::string stringLiteral(const std::string &str);
    static std::string translateIndentation(std::string &&code, const std::string &indentation);
    // Throws JsonNameCollisionError
    static void checkJsonNameCollisions(const Type *parentType, const AliasedNames &aliasedNames, const std::vector<std::string> &jsonNames);

protected:
    struct Function {
        const Type *type;
        std::string name;
        std::string body;
    };

    static const char *const signature;

    std::vector<std::string> classNamespaces;
    std::string className;

    std::vector<std::string> typeIncludes;

    std::vector<Function> functions;
    std::map<std::string, std::string> functionNames;
    std::set<std::string> usedFunctionNames;
    std::vector<std::pair<std::string, std::string> > virtualTypedefs;
    std::set<std::string> resolvedVirtualTypenames;
    std::vector<const Type *> entryTypes;
    unsigned featureBits = 0;

    std::string generateVirtualTypedefs(const std::string &indent);
    std::string generateFunctionName(const char *prefix, const Type *type);
    std::string beginNamespace() const;
    std::string endNamespace() const;

private:
    const StringType *mStringType;
    Settings mSettings;
    std::map<std::string, std::string> nameAliases;

};

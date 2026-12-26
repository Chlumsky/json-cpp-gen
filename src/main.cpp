
//\\//\\//\\//\\//\\//\\//\\//\\//\\//\\//\\//\\//\\//
//
//  JSON-CPP-GEN v1.1 by Viktor Chlumsky (c) 2021 - 2026
//  A generator of JSON parser & serializer C++ code from structure header files
//
//  Usage: json-cpp-gen configuration.json
//
//  https://github.com/Chlumsky/json-cpp-gen
//  See GitHub page for configuration format and licensing info
//

#include <cstdio>
#include <string>
#include <iterator>
#include "AbsPath.h"
#include "TypeSet.h"
#include "types/IntegerType.h"
#include "types/StringType.h"
#include "types/ConstStringType.h"
#include "types/TypeAlias.h"
#include "container-templates/OptionalContainerTemplate.h"
#include "container-templates/ArrayContainerTemplate.h"
#include "container-templates/FixedArrayContainerTemplate.h"
#include "container-templates/StaticArrayContainerTemplate.h"
#include "container-templates/ObjectContainerTemplate.h"
#include "container-templates/ObjectMapContainerTemplate.h"
#include "text-file-io.h"
#include "LineEndingStats.h"
#include "HeaderParser.h"
#include "ParserGenerator.h"
#include "SerializerGenerator.h"
#include "type-listing.h"
#include "../generated/ConfigurationParser.h"
#include "../generated/TypeListingSerializer.h"

#define PROGRAM_NAME "json-cpp-gen"
#ifdef _WIN32
    #define PROGRAM_FILE_NAME PROGRAM_NAME ".exe"
#else
    #define PROGRAM_FILE_NAME PROGRAM_NAME
#endif

static bool containsString(const std::vector<std::string> &list, const std::string &needle) {
    for (const std::string &str : list) {
        if (str == needle)
            return true;
    }
    return false;
}

static const StringType *findStringType(const TypeSet &typeSet, const std::string &name) {
    if (const Type *type = typeSet.find(name))
        return type->stringType();
    return nullptr;
}

static const ArrayContainerTemplate *findArrayContainerTemplate(const TypeSet &typeSet, const std::string &name) {
    if (const ContainerTemplate<> *containerTemplate = typeSet.findContainerTemplate<>(name))
        return containerTemplate->arrayContainerTemplate();
    return nullptr;
}

static bool validateClassName(const std::string &name) {
    for (char c : name) {
        if (isWhitespace(c))
            return false;
    }
    return QualifiedName::validate(name);
}

static int lineAtPosition(const std::string &str, int position) {
    int line = 1;
    for (char c : str) {
        if (!position--)
            break;
        if (c == '\n')
            ++line;
    }
    return line;
}

static std::string visualizeErrorPosition(const std::string &str, int position, const std::string &indent) {
    int strLen = int(str.size());
    if (position >= strLen)
        return std::string();
    std::string output;
    int caretPos = 0;
    if (position <= 32) {
        if (strLen > 64)
            output = indent+str.substr(0, 64)+"...";
        else
            output = indent+str.substr(0, strLen);
        caretPos = position;
    } else {
        if (strLen-(position-32) > 64)
            output = indent+"..."+str.substr(position-32, 64)+"...";
        else
            output = indent+"..."+str.substr(position-32, strLen-(position-32));
        caretPos = 35;
    }
    for (char &c : output) {
        if (c == '\r' || c == '\n')
            c = ' ';
    }
    output.push_back('\n');
    output += indent;
    for (int i = 0; i < caretPos; ++i)
        output.push_back(' ');
    output.push_back('^');
    output.push_back('\n');
    return output;
}

static bool isRelativeIncludePath(const std::string &include) {
    // Include entries enclosed in <> or "" are used verbatim, others are relative
    return !include.empty() && include.front() != '<' && include.front() != '"';
}

// Converts path relative to configuration file filePath to be relative to configuration file rootPath
static void rebasePath(std::string &path, const AbsPath &filePath, const AbsPath &rootPath) {
    if (!path.empty())
        path = (filePath+path)-rootPath;
}

static void rebaseConfigPaths(Configuration &config, const AbsPath &filePath, const AbsPath &rootPath) {
    for (std::string &input : config.inputs)
        rebasePath(input, filePath, rootPath);
    for (std::string &include : config.includes) {
        if (isRelativeIncludePath(include))
            rebasePath(include, filePath, rootPath);
    }
    std::vector<Configuration::GeneratorDef> *parserAndSerializerLists[] = { &config.parsers, &config.serializers };
    for (std::vector<Configuration::GeneratorDef> *generatorDefs : parserAndSerializerLists) {
        for (Configuration::GeneratorDef &generatorDef : *generatorDefs) {
            for (std::string &include : generatorDef.replacementIncludes) {
                if (isRelativeIncludePath(include))
                    rebasePath(include, filePath, rootPath);
            }
            rebasePath(generatorDef.headerOutput, filePath, rootPath);
            rebasePath(generatorDef.sourceOutput, filePath, rootPath);
        }
    }
    rebasePath(config.typeListingOutput, filePath, rootPath);
}

template <typename T>
static void transprepend(std::vector<T> &dst, std::vector<T> &src) {
    dst.insert(dst.begin(), std::make_move_iterator(src.begin()), std::make_move_iterator(src.end()));
}

// Loads configuration file at filePath, merged with its chain of base configurations.
// All relative paths in the result are relative to filePath.
static bool loadConfiguration(Configuration &config, const AbsPath &filePath, const std::string &displayName, std::vector<std::string> &configChain) {
    for (const std::string &chainPath : configChain) {
        if (chainPath == filePath.string()) {
            fprintf(stderr, "Error: Cyclic configuration dependency '%s'\n", displayName.c_str());
            return false;
        }
    }
    configChain.push_back(filePath.string());

    std::string configString;
    if (!readTextFile(configString, filePath.cStr())) {
        fprintf(stderr, "Error: Could not read configuration file '%s'\n", displayName.c_str());
        return false;
    }
    if (ConfigurationParser::Error error = ConfigurationParser::parse(config, configString.c_str())) {
        fprintf(stderr,
            "Error: Malformed configuration file '%s'\n"
            "       %s at position %d (line %d)\n"
            "%s",
            displayName.c_str(), error.typeString(), error.position, lineAtPosition(configString, error.position),
            visualizeErrorPosition(configString, error.position, "       ").c_str()
        );
        return false;
    }
    if (config.extends.empty())
        return true;

    AbsPath baseFilePath = filePath+config.extends;
    Configuration base;
    if (!loadConfiguration(base, baseFilePath, baseFilePath-AbsPath::workingDirectory, configChain))
        return false;
    rebaseConfigPaths(base, baseFilePath, filePath);

    // Parsing this file again over the base configuration's individual values overrides only those present in this file (cannot fail - already parsed successfully above)
    config = Configuration();
    config.settings = base.settings;
    config.stringType = base.stringType;
    config.typeListingOutput = base.typeListingOutput;
    ConfigurationParser::parse(config, configString.c_str());

    // Lists and maps now only contain this file's entries, so base entries are added in front
    transprepend(config.inputs, base.inputs);
    transprepend(config.includes, base.includes);
    transprepend(config.parsers, base.parsers);
    transprepend(config.serializers, base.serializers);
    config.typeAliases.insert(base.typeAliases.begin(), base.typeAliases.end()); // does not overwrite this file's entries
    config.nameAliases.insert(base.nameAliases.begin(), base.nameAliases.end());
    transprepend(config.signedIntegerTypes, base.signedIntegerTypes);
    transprepend(config.unsignedIntegerTypes, base.unsignedIntegerTypes);
    transprepend(config.stringTypes, base.stringTypes);
    transprepend(config.constStringTypes, base.constStringTypes);
    transprepend(config.arrayContainerTypes, base.arrayContainerTypes);
    transprepend(config.fixedArrayContainerTypes, base.fixedArrayContainerTypes);
    transprepend(config.staticArrayContainerTypes, base.staticArrayContainerTypes);
    transprepend(config.objectContainerTypes, base.objectContainerTypes);
    transprepend(config.objectMapContainerTypes, base.objectMapContainerTypes);
    transprepend(config.optionalContainerTypes, base.optionalContainerTypes);
    return true;
}

int main(int argc, const char *const *argv) {

    if (argc < 2) {
        fputs(
            "Usage: " PROGRAM_FILE_NAME " configuration.json\n"
            "See the documentation for information about the structure of the configuration file.\n",
            stderr
        );
        return 0;
    }

    AbsPath configPath(argv[1]);
    Configuration config;
    {
        std::vector<std::string> configChain;
        if (!loadConfiguration(config, configPath, argv[1], configChain))
            return -1;
    }

    if (config.parsers.empty() && config.serializers.empty() && config.typeListingOutput.empty()) {
        fputs("No output requested\n", stderr);
        return 0;
    }

    // Validate output class names
    for (const Configuration::GeneratorDef &parserDef : config.parsers) {
        if (!validateClassName(parserDef.name)) {
            fprintf(stderr, "Error: Parser class name '%s' is not a valid identifier\n", parserDef.name.c_str());
            return -1;
        }
    }
    for (const Configuration::GeneratorDef &serializerDef : config.serializers) {
        if (!validateClassName(serializerDef.name)) {
            fprintf(stderr, "Error: Serializer class name '%s' is not a valid identifier\n", serializerDef.name.c_str());
            return -1;
        }
    }

    TypeSet typeSet;
    { // CUSTOM TYPE DEFINITIONS
        for (const std::string &signedIntegerTypeName : config.signedIntegerTypes) {
            if (QualifiedName::validate(signedIntegerTypeName))
                typeSet.root().establishSymbol(QualifiedName(signedIntegerTypeName), false)->type = std::unique_ptr<Type>(new IntegerType(true, Generator::safeName(signedIntegerTypeName)));
            else
                fprintf(stderr, "Error: Signed integer type '%s' is not a simple type name\n", signedIntegerTypeName.c_str());
        }
        for (const std::string &unsignedIntegerTypeName : config.unsignedIntegerTypes) {
            if (QualifiedName::validate(unsignedIntegerTypeName))
                typeSet.root().establishSymbol(QualifiedName(unsignedIntegerTypeName), false)->type = std::unique_ptr<Type>(new IntegerType(false, Generator::safeName(unsignedIntegerTypeName)));
            else
                fprintf(stderr, "Error: Unsigned integer type '%s' is not a simple type name\n", unsignedIntegerTypeName.c_str());
        }
        for (const Configuration::StringDef &stringDef : config.stringTypes) {
            if (QualifiedName::validate(stringDef.name))
                typeSet.root().establishSymbol(QualifiedName(stringDef.name), false)->type = std::unique_ptr<Type>(new StringType(Generator::safeName(stringDef.name), stringDef.api));
            else
                fprintf(stderr, "Error: String type '%s' is not a simple type name\n", stringDef.name.c_str());
        }
        for (const Configuration::ConstStringDef &fixedStringDef : config.constStringTypes) {
            if (const StringType *dynamicStringType = findStringType(typeSet, fixedStringDef.stringType)) {
                if (QualifiedName::validate(fixedStringDef.name))
                    typeSet.root().establishSymbol(QualifiedName(fixedStringDef.name), false)->type = std::unique_ptr<Type>(new ConstStringType(Generator::safeName(fixedStringDef.name), dynamicStringType, fixedStringDef.api));
                else
                    fprintf(stderr, "Error: Fixed string type '%s' is not a simple type name\n", fixedStringDef.name.c_str());
            } else
                fprintf(stderr, "Error: String type '%s' not found, skipping fixed string type '%s'\n", fixedStringDef.stringType.c_str(), fixedStringDef.name.c_str());
        }
        for (const Configuration::ArrayContainerDef &arrayContainerDef : config.arrayContainerTypes)
            typeSet.addContainerTemplate(std::unique_ptr<ContainerTemplate<> >(new ArrayContainerTemplate(Generator::safeName(arrayContainerDef.name), arrayContainerDef.api)));
        for (const Configuration::FixedArrayContainerDef &fixedArrayContainerDef : config.fixedArrayContainerTypes) {
            if (const ArrayContainerTemplate *arrayContainerTemplate = findArrayContainerTemplate(typeSet, fixedArrayContainerDef.arrayContainerType))
                typeSet.addContainerTemplate(std::unique_ptr<ContainerTemplate<> >(new FixedArrayContainerTemplate(Generator::safeName(fixedArrayContainerDef.name), arrayContainerTemplate, fixedArrayContainerDef.api)));
            else
                fprintf(stderr, "Error: Array container type '%s' not found, skipping fixed array container type '%s'\n", fixedArrayContainerDef.arrayContainerType.c_str(), fixedArrayContainerDef.name.c_str());
        }
        for (const Configuration::StaticArrayContainerDef &staticArrayContainerDef : config.staticArrayContainerTypes)
            typeSet.addContainerTemplate(std::unique_ptr<ContainerTemplate<int> >(new StaticArrayContainerTemplate(Generator::safeName(staticArrayContainerDef.name), staticArrayContainerDef.api)));
        for (const Configuration::ObjectContainerDef &objectContainerDef : config.objectContainerTypes) {
            if (const Type *keyType = typeSet.find(objectContainerDef.keyType))
                typeSet.addContainerTemplate(std::unique_ptr<ContainerTemplate<> >(new ObjectContainerTemplate(Generator::safeName(objectContainerDef.name), keyType, objectContainerDef.api)));
            else
                fprintf(stderr, "Error: Key type '%s' not found, skipping object container type '%s'\n", objectContainerDef.keyType.c_str(), objectContainerDef.name.c_str());
        }
        for (const Configuration::ObjectMapContainerDef &objectMapContainerDef : config.objectMapContainerTypes)
            typeSet.addContainerTemplate(std::unique_ptr<ContainerTemplate<const Type *> >(new ObjectMapContainerTemplate(Generator::safeName(objectMapContainerDef.name), objectMapContainerDef.api)));
        for (const Configuration::OptionalContainerDef &optionalContainerDef : config.optionalContainerTypes)
            typeSet.addContainerTemplate(std::unique_ptr<ContainerTemplate<> >(new OptionalContainerTemplate(Generator::safeName(optionalContainerDef.name), optionalContainerDef.api)));
    }

    // TYPE ALIASES
    for (const std::map<std::string, std::string>::value_type &typeAlias : config.typeAliases) {
        if (!typeAlias.first.empty() && !QualifiedName::validate(typeAlias.first)) {
            fprintf(stderr, "Error: Type alias '%s' is not a simple type name\n", typeAlias.first.c_str());
            continue;
        }
        if (!typeAlias.first.empty() && typeSet.find(typeAlias.first)) {
            fprintf(stderr, "Error: Type alias '%s' conflicts with an existing type\n", typeAlias.first.c_str());
            continue;
        }
        if (!typeSet.addAlias(typeAlias.first, typeAlias.second)) {
            fprintf(stderr, "Error: Cyclic alias '%s', aborting\n", typeAlias.first.c_str());
            return -1;
        }
    }

    // NAME ALIASES
    for (const std::map<std::string, std::string>::value_type &nameAlias : config.nameAliases) {
        if (nameAlias.second.find('\0') != std::string::npos) {
            fprintf(stderr, "Error: Name alias of '%s' contains a null character, aborting\n", nameAlias.first.c_str());
            return -1;
        }
    }

    // INPUT SOURCE FILES
    LineEndingStats lineEndingStats;
    int totalParserPasses = 0;
    for (HeaderParser::Pass parserPass; parserPass; ++parserPass, ++totalParserPasses) {
        for (const std::string &input : config.inputs) {
            std::string inputString;
            if (!readTextFile(inputString, (configPath+input).cStr())) {
                fprintf(stderr, "Error: Failed to open input file '%s', aborting\n", input.c_str());
                return -1;
            }
            if (HeaderParser::Error parseError = parseHeader(parserPass, typeSet, inputString)) {
                fprintf(stderr,
                    "Error: Failed to parse input file '%s', aborting\n"
                    "       %s at position %d (line %d)\n"
                    "%s",
                    input.c_str(), parseError.typeString(), parseError.position, lineAtPosition(inputString, parseError.position),
                    visualizeErrorPosition(inputString, parseError.position, "       ").c_str()
                );
            #if !defined(NDEBUG) && defined(DUMP_TYPESET)
                fprintf(stderr, "\nROOT NAMESPACE DUMP:\n%s\n", typeSet.root().dump().c_str());
            #endif
                return -1;
            }
            if (config.settings.cppLineEndings == Settings::LineEndingStyle::SAME_AS_INPUT && totalParserPasses == 0)
                lineEndingStats.process(inputString);
        }
    }
    if (config.settings.cppLineEndings == Settings::LineEndingStyle::SAME_AS_INPUT)
        config.settings.cppLineEndings = lineEndingStats.majorityStyle();
#ifndef NDEBUG
    fprintf(stderr, "Header parser passes: %d\n", totalParserPasses);
#endif

    // TYPE FINALIZATION
    if (const Type *badType = typeSet.compile()) {
        fprintf(stderr, "Error: Cyclic definition of type '%s', aborting\n", badType->name().body().c_str());
        return -1;
    }

    // STRING TYPE DEFINITION
    const StringType *stringType = findStringType(typeSet, config.stringType);
    if (!stringType) {
        fprintf(stderr, "Error: String type '%s' not found, aborting\n", config.stringType.c_str());
        return -1;
    }
    if (stringType->name().body() == "std::string" && stringType->name().suffix().empty() && !containsString(config.includes, "<string>")) {
        fputs("Note: Adding <string> to include files\n", stderr);
        config.includes.push_back("<string>");
    }

    bool typesMissing = false;

    // OUTPUT PARSERS
    for (const Configuration::GeneratorDef &parserDef : config.parsers) {
        ParserGenerator parserGen(parserDef.name, stringType, config.settings, config.nameAliases);
        AbsPath headerPath = configPath+parserDef.headerOutput;
        AbsPath sourcePath = configPath+parserDef.sourceOutput;
        if (parserDef.replacementIncludes.empty()) {
            for (const std::string &include : config.includes)
                parserGen.addTypeInclude(*include.c_str() == '<' || *include.c_str() == '"' ? include : "\""+(configPath+include-headerPath)+"\"");
            for (const std::string &input : config.inputs)
                parserGen.addTypeInclude("\""+(configPath+input-headerPath)+"\"");
        } else {
            for (const std::string &include : parserDef.replacementIncludes)
                parserGen.addTypeInclude(*include.c_str() == '<' || *include.c_str() == '"' ? include : "\""+(configPath+include-headerPath)+"\"");
        }
        // TODO baseClass
        try {
            for (const std::string &typeName : parserDef.types) {
                if (const Type *type = parseType(typeSet, typeName)) {
                    if (!type->isIncomplete())
                        parserGen.generateParserFunction(type);
                    else {
                        fprintf(stderr, "Error: Type '%s' is incomplete, will not be parsed by '%s'\n", typeName.c_str(), parserDef.name.c_str());
                        typesMissing = true;
                    }
                } else {
                    fprintf(stderr, "Error: Type '%s' not found, will not be parsed by '%s'\n", typeName.c_str(), parserDef.name.c_str());
                    typesMissing = true;
                }
            }
        } catch (const Generator::JsonNameCollisionError &error) {
            fprintf(stderr, "Error: JSON name \"%s\" of '%s::%s' is not unique, aborting\n", error.aliasedName.first.c_str(), error.parentType->name().body().c_str(), error.aliasedName.second.c_str());
            return -1;
        }
        std::string header = Generator::translateIndentation(parserGen.generateHeader(), config.settings.cppIndentation);
        std::string source = Generator::translateIndentation(parserGen.generateSource(headerPath-sourcePath), config.settings.cppIndentation);
        if (!parserDef.headerOutput.empty() && !writeTextFile(header, headerPath.cStr(), config.settings.cppLineEndings)) {
            fprintf(stderr, "Error: Failed to write output header file '%s'\n", parserDef.headerOutput.c_str());
            return -1;
        }
        if (!parserDef.sourceOutput.empty() && !writeTextFile(source, sourcePath.cStr(), config.settings.cppLineEndings)) {
            fprintf(stderr, "Error: Failed to write output source file '%s'\n", parserDef.sourceOutput.c_str());
            return -1;
        }
    }

    // OUTPUT SERIALIZERS
    for (const Configuration::GeneratorDef &serializerDef : config.serializers) {
        SerializerGenerator serializerGen(serializerDef.name, stringType, config.settings, config.nameAliases);
        AbsPath headerPath = configPath+serializerDef.headerOutput;
        AbsPath sourcePath = configPath+serializerDef.sourceOutput;
        if (serializerDef.replacementIncludes.empty()) {
            for (const std::string &include : config.includes)
                serializerGen.addTypeInclude(*include.c_str() == '<' || *include.c_str() == '"' ? include : "\""+(configPath+include-headerPath)+"\"");
            for (const std::string &input : config.inputs)
                serializerGen.addTypeInclude("\""+(configPath+input-headerPath)+"\"");
        } else {
            for (const std::string &include : serializerDef.replacementIncludes)
                serializerGen.addTypeInclude(*include.c_str() == '<' || *include.c_str() == '"' ? include : "\""+(configPath+include-headerPath)+"\"");
        }
        // TODO baseClass
        try {
            for (const std::string &typeName : serializerDef.types) {
                if (const Type *type = parseType(typeSet, typeName)) {
                    if (!type->isIncomplete())
                        serializerGen.generateSerializerFunction(type);
                    else {
                        fprintf(stderr, "Error: Type '%s' is incomplete, will not be serialized by '%s'\n", typeName.c_str(), serializerDef.name.c_str());
                        typesMissing = true;
                    }
                } else {
                    fprintf(stderr, "Error: Type '%s' not found, will not be serialized by '%s'\n", typeName.c_str(), serializerDef.name.c_str());
                    typesMissing = true;
                }
            }
        } catch (const Generator::JsonNameCollisionError &error) {
            fprintf(stderr, "Error: JSON name \"%s\" of '%s::%s' is not unique, aborting\n", error.aliasedName.first.c_str(), error.parentType->name().body().c_str(), error.aliasedName.second.c_str());
            return -1;
        }
        std::string header = Generator::translateIndentation(serializerGen.generateHeader(), config.settings.cppIndentation);
        std::string source = Generator::translateIndentation(serializerGen.generateSource(headerPath-sourcePath), config.settings.cppIndentation);
        if (!serializerDef.headerOutput.empty() && !writeTextFile(header, headerPath.cStr(), config.settings.cppLineEndings)) {
            fprintf(stderr, "Error: Failed to write output header file '%s'\n", serializerDef.headerOutput.c_str());
            return -1;
        }
        if (!serializerDef.sourceOutput.empty() && !writeTextFile(source, sourcePath.cStr(), config.settings.cppLineEndings)) {
            fprintf(stderr, "Error: Failed to write output source file '%s'\n", serializerDef.sourceOutput.c_str());
            return -1;
        }
    }

    // OUTPUT TYPE LISTING
    if (!config.typeListingOutput.empty()) {
        std::string typeListingJson;
        TypeListingSerializer::serialize(typeListingJson, listTypes(typeSet.root(), config.nameAliases));
        if (!writeTextFile(typeListingJson, (configPath+config.typeListingOutput).cStr(), config.settings.cppLineEndings)) {
            fprintf(stderr, "Error: Failed to write type listing file '%s'\n", config.typeListingOutput.c_str());
            return -1;
        }
    }

    return typesMissing ? -1 : 0;
}

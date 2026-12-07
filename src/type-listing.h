
#pragma once

#include <string>
#include <map>
#include "TypeListing.h"
#include "Namespace.h"

TypeListing listTypes(const Namespace &rootNamespace, const std::map<std::string, std::string> &nameAliases);

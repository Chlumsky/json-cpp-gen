
#pragma once

#include <string>
#include <vector>
#include <map>

// This file is not available to the JSON-CPP header parser

typedef std::string String;
typedef std::vector<int> IntVector;
template <typename T>
using List = std::vector<T>;
typedef String Text;
typedef std::map<String, IntVector> Dict;
typedef float Matrix[2][2];
typedef unsigned char byte;
typedef double real;
typedef std::vector<advanced_type_aliases::Point> Points;

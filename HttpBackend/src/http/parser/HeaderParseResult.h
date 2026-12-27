#pragma once 
#include "HttpParseStatus.h"
#include <unordered_map>
#include <string>

struct HeaderParseResult
{
    HttpParseStatus status;
    std::unordered_map<std::string, std::string> headers;
};
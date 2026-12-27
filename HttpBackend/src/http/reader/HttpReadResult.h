#pragma once
#include <string>
#include "HttpReadStatus.h"

struct HttpReadResult
{
public:
    HttpReadStatus status;
    std::string request;  
};

std::string StatusToString(HttpReadStatus status);
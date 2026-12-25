#pragma once
#include <string>
#include <algorithm>

enum class HttpMethod
{
    Get,
    Post,
    Put,
    Delete,
    Patch,
    Unknow
};

std::string MethodToString(HttpMethod method);
HttpMethod StringToMethod(const std::string& method);
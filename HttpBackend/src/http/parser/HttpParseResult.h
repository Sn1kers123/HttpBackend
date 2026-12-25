#pragma once

#include "HttpParseStatus.h"
#include "../core/HttpRequest.h"

struct HttpParseResult
{
    HttpParseStatus status;
    HttpRequest request;
};

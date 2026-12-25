#pragma once

#include <string>
#include "HttpMethod.h"

struct RequestLine
{
	std::string path;
	HttpMethod method;
	std::string version;
};
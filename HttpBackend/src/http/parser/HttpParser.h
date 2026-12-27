#pragma once

#include <string_view>
#include "../core/HttpRequest.h"
#include "HttpParseResult.h"
#include "HeaderParseResult.h"

class HttpParser
{
public:
	HttpParser() = default;
	static HttpParseResult Parse(std::string request);
private:
	static std::string ParseBody(std::string_view);
	static HeaderParseResult ParseHeader(std::string_view);
	static RequestLine ParseRequestLine(std::string_view request);
	static std::string ExtractPath(std::string_view target);
	static bool isValidRequestLine(const RequestLine& line);
};
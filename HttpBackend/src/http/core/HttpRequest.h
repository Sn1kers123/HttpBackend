#pragma once
#include <string>
#include <unordered_map>
#include "RequestLine.h"
#include "HttpMethod.h"

struct HttpRequest
{
public:
	
	HttpRequest(HttpMethod method,
		std::string path, 
		std::string version, 
		std::unordered_map<std::string, std::string> headers, 
		std::string body);

	HttpRequest() = default;

	HttpMethod method;
	std::string path;
	std::string version;
	std::unordered_map<std::string, std::string> headers;
	std::string body;
};
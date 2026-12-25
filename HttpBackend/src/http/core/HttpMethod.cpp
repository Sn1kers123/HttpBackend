#include "HttpMethod.h"

std::string MethodToString(HttpMethod method)
{

	switch (method)
	{
	case HttpMethod::Get:
		return "GET";
	case HttpMethod::Post:
		return "POST";
	case HttpMethod::Put:
		return "PUT";
	case HttpMethod::Delete:
		return "DELETE";
	case HttpMethod::Patch:
		return "PATCH";
	default:
		return "unknown";
	}
}

HttpMethod StringToMethod(const std::string& method)
{

	std::string value = method;
	std::ranges::transform(value, value.begin(),
		[](unsigned char c)
		{
			return std::toupper(c);
		});

	if (method == "GET")
		return HttpMethod::Get;
	else if (method == "PUT")
		return HttpMethod::Put;
	else if (method == "PATCH")
		return HttpMethod::Patch;
	else if (method == "DELETE")
		return HttpMethod::Delete;
	else if (method == "POST")
		return HttpMethod::Post;
	else return HttpMethod::Unknow;
}


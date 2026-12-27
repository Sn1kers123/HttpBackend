#include "HttpRequest.h"

HttpRequest::HttpRequest(HttpMethod method, std::string path, std::string version, std::unordered_map<std::string, std::string> headers, std::string body)
	:method(method),
	path(path),
	version(version),
	headers(headers),
	body(body)
{
}

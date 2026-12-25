#include "HttpParser.h"

HttpParseResult HttpParser::Parse(std::string request)
{
	const auto requestLineEnd = request.find("\r\n");

	if (requestLineEnd == std::string::npos)
	{
		return { HttpParseStatus::InvalidRequestLine, {} };
	}

	const std::string_view requestLine(
		request.data(),
		requestLineEnd);

	 auto parsedRequestLine =
		ParseRequestLine(requestLine);

	 if (!isValidRequestLine(parsedRequestLine))
	 {
		 return { HttpParseStatus::InvalidRequestLine,{} };
	 }

	 auto headerResult = ParseHeader(request);

	 if (headerResult.status != HttpParseStatus::Ok)
	 {
		 return {
			 headerResult.status,
			 {}
		 };
	 }

	 auto body = ParseBody(request);

	 return {
	 HttpParseStatus::Ok,
	 HttpRequest{
		parsedRequestLine.method,
		std::move(parsedRequestLine.path),
		std::move(parsedRequestLine.version),
		std::move(headerResult.headers),
		std::move(body) }
	 };
}

std::string HttpParser::ParseBody(std::string_view request)
{
	auto beginIndex = request.find("\r\n\r\n");

	if (beginIndex == std::string::npos)
	{
		return {};
	}

	beginIndex += 4;

	return std::string(request.substr(beginIndex));
}

HeaderParseResult HttpParser::ParseHeader(std::string_view request)
{
	std::unordered_map<std::string, std::string> headers;

	auto currentIndex = request.find("\r\n");

	if (currentIndex == std::string::npos)
		return HeaderParseResult{ HttpParseStatus::Ok, {} };

	currentIndex += 2;

	std::string key;
	std::string value;
	while (currentIndex < request.size())
	{
		if (request.compare(currentIndex, 2, "\r\n") == 0)
			break;

		auto keyIndex = request.find(':', currentIndex);

		if (keyIndex == std::string::npos)
			return HeaderParseResult{ HttpParseStatus::InvalidHeader, {} };

		key = request.substr(currentIndex, keyIndex - currentIndex);

		std::transform(
			key.begin(),
			key.end(),
			key.begin(),
			[](unsigned char character)
			{
				return static_cast<char>(std::tolower(character));
			});

		currentIndex = keyIndex + 1;
		while (currentIndex < request.size() && request[currentIndex] == ' ')
			++currentIndex;

		auto valueIndex = request.find("\r\n", currentIndex);
		if (valueIndex == std::string_view::npos)
			return HeaderParseResult{ HttpParseStatus::InvalidHeader, {} };

		value = request.substr(currentIndex, valueIndex - currentIndex);
		currentIndex = valueIndex + 2;


		headers[key] = value;
	}

	return HeaderParseResult{ HttpParseStatus::Ok ,headers };
}

RequestLine HttpParser::ParseRequestLine(std::string_view request)
{
	auto firstSpace = request.find(' ');

	if (firstSpace == std::string_view::npos || firstSpace == 0)
		return {};

	auto secondSpace = request.find(' ', firstSpace + 1);

	if (secondSpace == std::string_view::npos
		|| secondSpace == firstSpace + 1)
	{
		return {};
	}
		
	const std::string_view method =
		request.substr(0, firstSpace);

	const std::string_view target =
		request.substr(
			firstSpace + 1,
			secondSpace - firstSpace - 1);

	if (target.empty())
	{
		return {};
	}

	const std::string_view version =
		request.substr(secondSpace + 1);

	if (secondSpace + 1 >= request.size())
	{
		return {};
	}

	return RequestLine{ ExtractPath(target),  StringToMethod(std::string(method)), std::string(version)};
}

std::string HttpParser::ExtractPath(std::string_view target)
{
	if (target.empty())
		return "/";

	 if (target[0] == '/')
		 return std::string(target);
	
	 auto pathStart = target.find("://");

	 if (pathStart != std::string_view::npos)
	 {
		 auto pathOrigin = target.find("/", pathStart + 3);
		 if (pathOrigin == std::string_view::npos)
			 return "/";

		 return std::string(target.substr(pathOrigin));
	 }

	 return {};
}

bool HttpParser::isValidRequestLine(const RequestLine& line)
{
	if (line.method == HttpMethod::Unknow)
	{
		return false;
	}
	else if (line.path.empty())
	{
		return false;
	}
	else if (line.version.empty() || line.version != "HTTP/1.1")
	{
		return false;
	}

	return true;
}

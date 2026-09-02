#include "HttpReader.h"
#include <iostream>

HttpReader::HttpReader(SOCKET socket) : socket_(socket)
{
}

HttpReadResult HttpReader::Read()
{
    char temp[2048];

    while (true)
    {
        switch (GetRequestState())
        {
        case RequestState::Complete:
            return ReadCompleteRequest();

        case RequestState::Invalid:
            return { HttpReadStatus::InvalidRequest, {} };

        case RequestState::TooLarge:
            return { HttpReadStatus::RequestTooLarge, {} };

        case RequestState::Incomplete:
            break;
        }

        int bytes = recv(socket_, temp, sizeof(temp), 0);
        if (bytes > 0)
        {
            buffer.append(temp, bytes);
        }
        else if(bytes == 0)
        {
            return { HttpReadStatus::ConnectionClosed, {} };
        }
        else
        {
            return { HttpReadStatus::ReceiveError, {} };
        }
    }
}

RequestState HttpReader::GetRequestState() const
{
    const auto body = FindBodyStart();

    if (body == std::string::npos)
        return RequestState::Incomplete;

    if (!isValidHeaderSize(body))
    {
        return RequestState::TooLarge;
    }

    auto sizeContent = GetContentLength(body);

    if (sizeContent.status == ContentLengthStatus::Invalid)
    {
        return RequestState::Invalid;
    }

    if (!isValidBodySize(sizeContent.value))
    {
        return RequestState::TooLarge;
    }

    return buffer.size() >= GetRequestSize(body, sizeContent.value) ? RequestState::Complete : RequestState::Incomplete;
}

HttpReadResult HttpReader::ReadCompleteRequest()
{
    const auto body = FindBodyStart();
    const auto contentLength = GetContentLength(body);
    const auto requestSize = GetRequestSize(body, contentLength.value);

    std::string request = ExtractRequest(requestSize);

    return { HttpReadStatus::Complete, request };
}

std::size_t HttpReader::FindBodyStart() const
{
    auto pos = buffer.find("\r\n\r\n");
    if (pos == std::string::npos)
        return std::string::npos;
    return pos + 4;
}

ContentLengthResult HttpReader::GetContentLength(std::size_t headerEnd) const
{
    constexpr std::string_view kContentLength = "Content-Length: ";
    auto contentLengthPos = buffer.find(kContentLength);

    ContentLengthResult result{};
    result.status = ContentLengthStatus::Missing;
    result.value = 0;

    if (std::string::npos == contentLengthPos || contentLengthPos >= headerEnd)
    {
        return result;
    }

    auto contentBegin = contentLengthPos + kContentLength.size();
    auto contentEnd = buffer.find("\r\n", contentBegin);

    if (std::string::npos == contentEnd)
    {
        return result;
    }

    return ParseContentLength(contentBegin, contentEnd);
}

std::size_t HttpReader::GetRequestSize(std::size_t headerEnd, std::size_t contentLength) const
{
    if (contentLength > std::string::npos - headerEnd)
        return std::string::npos;

    return headerEnd + contentLength;
}

std::string HttpReader::ExtractRequest(std::size_t requestSize)
{
    std::string request = buffer.substr(0, requestSize);

    buffer.erase(0, requestSize);

    return request;
}

ContentLengthResult HttpReader::ParseContentLength(std::size_t begin, std::size_t end) const
{

    auto first = buffer.data() + begin;
    auto last = buffer.data() + end;

    while (first != last && *first == ' ')
    {
        ++first;
    }

    std::size_t contentLength = 0;

    auto [ptr, ec] = std::from_chars(first, last, contentLength);

   
    ContentLengthResult result;
   
    if (ec != std::errc{} || ptr != last)
    {
        result.status = ContentLengthStatus::Invalid;
        result.value = 0;
        return result;
    }

    result.status = ContentLengthStatus::Valid;
    result.value = contentLength;
    return result;
}

bool HttpReader::isValidBodySize(size_t size) const
{
    constexpr std::size_t kMaxBodySize = 10 * 1024 * 1024;

    return size <= kMaxBodySize;
}

bool HttpReader::isValidHeaderSize(size_t size) const
{
    constexpr std::size_t kMaxHeaderSize =  64 * 1024;
    return size <= kMaxHeaderSize;
}



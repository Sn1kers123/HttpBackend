#pragma once

#include <WinSock2.h>
#include <WS2tcpip.h>
#include <string>
#include <optional>
#include <charconv>

#include "ContentLengthResult.h"
#include "HttpReadResult.h"
#include "RequestState.h"

class HttpReader
{
public:
    explicit HttpReader(SOCKET socket);

    HttpReadResult Read();

private:

    RequestState GetRequestState() const;

    HttpReadResult ReadCompleteRequest();

    std::size_t FindBodyStart() const;

    ContentLengthResult GetContentLength(
        std::size_t headerEnd) const;

    std::size_t GetRequestSize(
        std::size_t headerEnd,
        std::size_t contentLength) const;

    std::string ExtractRequest(std::size_t requestSize);
    ContentLengthResult ParseContentLength(std::size_t begin, std::size_t end) const;

    bool isValidBodySize(size_t size) const;
    bool isValidHeaderSize(size_t size) const;

    SOCKET socket_;
    std::string buffer;
};
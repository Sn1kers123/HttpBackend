#pragma once

enum class HttpParseStatus
{
    Ok,
    InvalidRequestLine,
    InvalidHeader,
    InvalidVersion
};
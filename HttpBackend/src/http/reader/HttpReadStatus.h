#pragma once

enum class HttpReadStatus
{
    Complete,
    ConnectionClosed,
    ReceiveError,
    InvalidRequest,
    RequestTooLarge
};
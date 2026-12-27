#include "HttpReadResult.h"

std::string StatusToString(HttpReadStatus status)
{
	switch (status)
	{
	case HttpReadStatus::Complete:
		return "complete";
	case HttpReadStatus::ConnectionClosed:
		return "connection_closed";
	case HttpReadStatus::InvalidRequest:
		return "invalid_request";
	case HttpReadStatus::ReceiveError:
		return "receive_error";
	case HttpReadStatus::RequestTooLarge:
		return "request_too_large";
	default:
		return "unknown";
	}
}

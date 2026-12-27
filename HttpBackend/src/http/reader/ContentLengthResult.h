#pragma once
#include "ContentLengthStatus.h"
#include <cstddef>

struct ContentLengthResult
{
    ContentLengthStatus status;
    std::size_t value;
};
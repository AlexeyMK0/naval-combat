#pragma once

#include <cstdint>
#include <numeric>

namespace OverflowMath {

const extern uint64_t kMaxUint64/*  = std::numeric_limits<uint64_t>::max() */;
const extern uint64_t kMinUint64/*  = std::numeric_limits<uint64_t>::min() */;
uint64_t Add(uint64_t a, uint64_t b);
uint64_t Sub(uint64_t a, uint64_t b);

}
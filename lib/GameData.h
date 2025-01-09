#pragma once

#include <vector>
#include <cstdint>

namespace BattleShip {

using ShipType_t = int;

enum class ShotResult : uint8_t {
    kMiss = 0,
    kHit,
    kKilled,
    kDeadShip,
    kHitCell
};

struct Point {
    uint64_t x;
    uint64_t y;
    Point(uint64_t x = 0, uint64_t y = 0);
    // Point& operator=(const Point p);
    Point operator-(const Point& oth_p) const;
    Point operator+(const Point& oth_p) const;
    bool operator==(const Point& oth_p) const;
    bool operator!=(const Point& oth_p) const;
    bool operator<(const Point& oth_p) const;
};

struct GameParams {
    uint64_t height;
    uint64_t width;
    std::vector<uint64_t> enemy_ships_remains;
};

extern const Point kStartPos/*  {0, 0} */;
extern const GameParams kDefaultGameParams/*  {10, 10, {4, 3, 2, 1}} */;

}
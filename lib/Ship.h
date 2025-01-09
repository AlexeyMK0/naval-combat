#pragma once

#include <iostream>
#include <string>
#include <cstdint>

#include "GameData.h"

namespace BattleShip {

struct Ship {
    bool is_vertical = false;
    uint64_t hp;
    uint64_t length;
    Point pos;
    Ship(Point pos = Point(0, 0), uint64_t length = 1, bool is_vertical = false)
        : pos(pos)
        , length(length), hp(length)
        , is_vertical(is_vertical) {}
};

std::string ToString(const Ship& ship);

inline uint64_t GetShipWidth(const Ship& ship) {
    return (ship.is_vertical ? 1 : ship.length);
}

inline uint64_t GetShipHeigth(const Ship& ship) {
    return (ship.is_vertical ? ship.length : 1);
}

inline bool IsDead(const Ship& ship) {
    return ship.hp == 0;
}

std::ostream& operator<<(std::ostream& out, const Ship& ship);
std::istream& operator>>(std::istream& in, Ship& ship);


}
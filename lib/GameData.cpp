#include "GameData.h"

namespace BattleShip {

extern const Point kStartPos = Point(0, 0);
extern const GameParams kDefaultGameParams {10, 10, {4, 3, 2, 1}};



Point::Point(uint64_t x, uint64_t y) : 
        x(x), y(y) {}

Point Point::operator-(const Point& oth_p) const {
    return {x - oth_p.x, y - oth_p.y};
}

Point Point::operator+(const Point& oth_p) const {
    return {x + oth_p.x, y + oth_p.y};
}

bool Point::operator==(const Point& oth_p) const {
    return (x == oth_p.x) && (y == oth_p.y);
}

bool Point::operator!=(const Point& oth_p) const {
    return !this->operator==(oth_p);
}

bool Point::operator<(const Point& oth_p) const {
    if (y == oth_p.y) {
        return x < oth_p.x;
    }
    return y < oth_p.y;
}

}
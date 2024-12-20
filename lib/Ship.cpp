#include "Ship.h"

namespace BattleShip {

std::string ToString(const Ship& ship) {
    std::string ans = std::to_string(ship.length) + " ";
    ans.push_back((ship.is_vertical ? 'v' : 'h'));
    ans.push_back(' ');
    ans += std::to_string(ship.pos.x);
    ans.push_back(' ');
    ans += std::to_string(ship.pos.y);
    ans.push_back(' ');
    ans += std::to_string(ship.hp);
    return ans;
}

std::ostream& operator<<(std::ostream& out, const Ship& ship) {
    // out << ship.length << " " 
    //     << (ship.is_vertical ? 'v' : 'h') << " " 
    //     << ship.pos.x << " " << ship.pos.y;
    out << ToString(ship);
    return out;
}

std::istream& operator>>(std::istream& in, Ship& ship) {
    char is_vertical;
    in >> ship.length >> is_vertical >> ship.pos.x >> ship.pos.y;
    ship.is_vertical = (is_vertical == 'v');
    ship.hp = ship.length;
    return in;
}

}
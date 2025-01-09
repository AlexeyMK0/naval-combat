#include "BorderShipSetter.h"

#include <random>
#include <chrono>

static std::mt19937_64 rnd(std::chrono::steady_clock::now().time_since_epoch().count());

namespace BattleShip {

void BorderShipSetter::Clear() {
}

bool BorderShipSetter::SetShips(const GameParams& game_params, ShipContainer& container) const { 
    bool big_ships_are_vertical = (game_params.width == game_params.height ? 
        rnd() & 1 : game_params.width < game_params.height);
    bool start_at_max = /* rnd() &  */ 1;
    int64_t min_ship_type = FindMinimumShip(game_params);
    Point cur_point;
    Point line_dif;
    if (!big_ships_are_vertical) {
        line_dif = Point(0, 2);
        // if start at max then start setting from bottom
        cur_point = (start_at_max ? Point(0, game_params.height - 1) : Point(0, 0));
    } else {
        // if start at max then start setting from right
        line_dif = Point(2, 0);
        cur_point = (start_at_max ? Point(game_params.width - 1, 0) : Point(0, 0));
    }
    
    for (int64_t cur_type = game_params.enemy_ships_remains.size() - 1; cur_type > min_ship_type; --cur_type) {
        int64_t ship_number = game_params.enemy_ships_remains[cur_type];
        while (ship_number--) {
            Ship ship(cur_point, cur_type + 1, big_ships_are_vertical);
            if (!container.AddShip(ship, game_params)) {
                cur_point = (start_at_max ? cur_point - line_dif : cur_point + line_dif);
                cur_point = (big_ships_are_vertical ? Point(cur_point.x, 0) : Point(0, cur_point.y));
                ship = Ship(cur_point, cur_type + 1, big_ships_are_vertical);
                if (!container.AddShip(ship, game_params)) {
                    return false;
                }
            }
            cur_point = cur_point +
                (big_ships_are_vertical ? Point(0, ship.length + 1) : Point(ship.length + 1, 0));
        }
    }
    for (uint64_t i = 0; i < game_params.enemy_ships_remains[min_ship_type]; ++i) {
        if (!RandomlySetShip(min_ship_type + 1, container, game_params)) {
            return false;
        }
    }
    return true;
}


int64_t BorderShipSetter::FindMinimumShip(const GameParams& game_params) const {
    for (uint64_t i = 0; i < game_params.enemy_ships_remains.size(); ++i) {
        if (game_params.enemy_ships_remains[i] != 0) {
            return i;
        }
    }
    return 0;
}

Point BorderShipSetter::GetRandomPoint(const GameParams& game_params) const {
    Point ret(rnd() % game_params.width, rnd() % game_params.height);
    return ret;
}

bool BorderShipSetter::RandomlySetShip(uint64_t size, ShipContainer& container, const GameParams& game_params) const {
    const int16_t kMaxIter = 100;
    int16_t cur_iter = 0;
    bool ship_set = false;
    while (!ship_set && cur_iter < kMaxIter) {
        Ship ship(GetRandomPoint(game_params), size, rnd() & 1);
        if (container.AddShip(ship, game_params)) {
            ship_set = true;
        } else {
            ship.is_vertical = !ship.is_vertical;
            if (container.AddShip(ship, game_params)) {
                ship_set = true;
            }
        }
    }
    return ship_set;
}


}
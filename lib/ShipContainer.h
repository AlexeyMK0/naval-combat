#pragma once

#include <iostream>
#include <map>
#include <string>
#include <cstdint>

#include "GameData.h"
#include "Ship.h"

namespace BattleShip {

class ShipContainer {
 public:
    ShipContainer(const int types_count = 4);
    bool AddShip(const Ship& ship, const GameParams& game_params);
    bool ContainsShip(const Point& p) const;
    ShotResult Shot(Point p);
    uint64_t GetKilledCounter(ShipType_t type) const;
    const std::vector<Ship>& GetShips() const;
    void Clear();
    bool RectangleIsEmpty(const Point& start, const Point& end) const;
 private:
    std::vector<uint32_t> kill_count_;
    std::vector<Ship> ships_;
    // if index < 0 then this cell was shot
    std::map<Point, int32_t> ship_index_map_;
};

}
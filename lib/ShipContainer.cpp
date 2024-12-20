#include "ShipContainer.h"
#include "OverflowMath.h"

namespace BattleShip {

ShipContainer::ShipContainer(const int types_count)
    : kill_count_(types_count, 0) {}

bool ShipContainer::AddShip(const Ship& ship, const GameParams& game_params) {
    const uint64_t ship_width = GetShipWidth(ship);
    const uint64_t ship_heigth = GetShipHeigth(ship);
    Point left_up_cell = ship.pos;
    Point right_bottom_cell = ship.pos +
        Point(ship_width - 1, ship_heigth - 1);
    if (right_bottom_cell.y >= game_params.height ||
        right_bottom_cell.x >= game_params.width)
    {
        return false;
    }
    left_up_cell.x = OverflowMath::Sub(left_up_cell.x, 1);
    left_up_cell.y = OverflowMath::Sub(left_up_cell.y, 1);
    right_bottom_cell.x = OverflowMath::Add(right_bottom_cell.x, 1);
    right_bottom_cell.y = OverflowMath::Add(right_bottom_cell.y, 1);
    if (!RectangleIsEmpty(left_up_cell, right_bottom_cell))
    {
        return false;
    }
    ships_.push_back(ship);
    for (uint64_t i = 0; i < ship_heigth; ++i) {
        for (uint64_t j = 0; j < ship_width; ++j) {
            ship_index_map_[ship.pos + Point(j, i)] = ships_.size();
        }
    }
    return true;
}

bool ShipContainer::ContainsShip(const Point& p) const {
    return ship_index_map_.find(p) != ship_index_map_.end();
}

ShotResult ShipContainer::Shot(Point p) {
    if (!ContainsShip(p)) {
        return ShotResult::kMiss;
    }
    Ship& cur_ship = ships_[std::abs(ship_index_map_[p]) - 1];
    if (ship_index_map_[p] < 0) {
        return IsDead(cur_ship) ? ShotResult::kDeadShip : ShotResult::kHitCell;
    }
    ship_index_map_[p] = -ship_index_map_[p];
    --cur_ship.hp;
    if (cur_ship.hp == 0) {
        ++kill_count_[cur_ship.length - 1];
        return ShotResult::kKilled;
    }
    return ShotResult::kHit;
}

uint64_t ShipContainer::GetKilledCounter(ShipType_t type) const {
    return kill_count_[type];
}

const std::vector<Ship>& ShipContainer::GetShips() const {
    return ships_;
}

void ShipContainer::Clear() {
    ships_.clear();
    std::fill(kill_count_.begin(), kill_count_.end(), 0);
    ship_index_map_.clear();
}


bool ShipContainer::RectangleIsEmpty(const Point& start, const Point& end) const {
    const uint64_t rect_width = end.x - start.x + 1;
    const uint64_t rect_heigth = end.y - start.y + 1;
    for (uint64_t i = 0; i < rect_heigth; ++i) {
        for (uint64_t j = 0; j < rect_width; ++j) {
            if (ContainsShip(start + Point(j, i))) {
                return false;
            }
        }
    }
    return true;
}

}
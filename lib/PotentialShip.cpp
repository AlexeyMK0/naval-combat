#include "PotentialShip.h"

#include <iostream>

#include "OverflowMath.h"

namespace BattleShip {

void PotentialShip::AddCell(Point p, const GameParams& game_params) {
    Point left_up_cell; 
    Point right_bottom_cell; 
        left_up_cell = Point(OverflowMath::Sub(p.x, 1), OverflowMath::Sub(p.y, 1));
        right_bottom_cell = Point(std::min(OverflowMath::Add(p.x, 1), game_params.width - 1),  
            std::min(OverflowMath::Add(p.y, 1), game_params.height - 1));
    if (!ShipIsEmpty()) {
        if (!KnowOrientation()) {
            SetOrientation(GetMinCell(), p);
        }
        if (is_vertical_) {
            left_up_cell.x = right_bottom_cell.x = p.x;
        } else {
            left_up_cell.y = right_bottom_cell.y = p.y;
        }
    }
    ship_cells_.insert(p);
    potential_cells_.erase(p);
    for (Point cur_point = left_up_cell; cur_point.y <= right_bottom_cell.y; ++cur_point.y) {
        for (cur_point.x = left_up_cell.x; cur_point.x <= right_bottom_cell.x; ++cur_point.x) {
            if (ship_cells_.find(cur_point) != ship_cells_.end()) {
                continue;
            }
            potential_cells_.insert(cur_point);
        }
    }
}

Ship PotentialShip::GetShip() const {
    Point min_cell = GetMinCell();
    Point max_cell = GetMaxCell();
    uint64_t length = std::max(max_cell.x - min_cell.x, max_cell.y - min_cell.y) + 1;
    return Ship(min_cell, length, is_vertical_);
}

void PotentialShip::Clear() {
    ship_cells_.clear();
    potential_cells_.clear();
}

Point PotentialShip::PopPotentialCell() {
    while (!PointCanBeInShip(*potential_cells_.begin())) {
        potential_cells_.erase(potential_cells_.begin());
    }
    // Print();
    Point p = *potential_cells_.begin();
    *potential_cells_.erase(potential_cells_.begin());
    return p;
}

bool PotentialShip::ShipIsEmpty() const {
    return ship_cells_.size() == 0;
}

bool PotentialShip::HasPotentialCells() const {
    return potential_cells_.size() != 0;
}



void PotentialShip::Print() const {
    std::cout << "Potential cells:\n";
    for (auto p : potential_cells_) {
        std::cout << p.x << " " << p.y << "\n";
    }
    std::cout << "Ship cells:\n";
    for (auto p : ship_cells_) {
        std::cout << p.x << " " << p.y << "\n";
    }
}



Point PotentialShip::GetMinCell() const {
    return *ship_cells_.begin();
}

Point PotentialShip::GetMaxCell() const {
    return *(--ship_cells_.end());
}

void PotentialShip::SetOrientation(Point p1, Point p2) {
    is_vertical_ = p1.x == p2.x;
}

bool PotentialShip::KnowOrientation() const {
    return ship_cells_.size() >= 2;
}

bool PotentialShip::PointCanBeInShip(Point p) const {
    if (ShipIsEmpty()) {
        return true;
    }
    Point min_cell = GetMinCell();
    std::cout << "Min cell: x: " << min_cell.x << " y: " << min_cell.y << "\n";
    if (!KnowOrientation()) {
        return (p.x == min_cell.x) || (p.y == min_cell.y);
    } else {
        return ((p.x == min_cell.x) && is_vertical_) || ((p.y == min_cell.y) && !is_vertical_);
    }
}

}
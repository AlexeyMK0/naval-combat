#pragma once

#include "GameData.h"
#include "Ship.h"

#include <list>
#include <set>


namespace BattleShip {

class PotentialShip final {
 public:
    PotentialShip() = default;
    void AddCell(Point p, const GameParams& game_params);
    Ship GetShip() const;
    void Clear();
    Point PopPotentialCell();
    bool ShipIsEmpty() const;
    bool HasPotentialCells() const;

 private:
    void Print() const;
    Point GetMinCell() const;
    Point GetMaxCell() const;
    void SetOrientation(Point p1, Point p2);
    bool KnowOrientation() const;
    bool PointCanBeInShip(Point p) const;
 private:
    bool is_vertical_;
    std::set<Point> ship_cells_;
    std::set<Point> potential_cells_;
};

};
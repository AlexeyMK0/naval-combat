#pragma once

#include "Shooter.h"

#include <cstdint>

#include "PotentialShip.h"

namespace BattleShip {

class DiagonalShooter final : public Shooter {
    using Diagonal_t = int32_t;
    const static Point kStartPoint;
 public:
    DiagonalShooter() = default;
    // virtual ~DiagonalShooter();
    virtual std::shared_ptr<EnemyField> CreatePreferedField() const;
    virtual Point Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params);
    virtual void SetShotResult(ShotResult shot_result, const GameParams& params);
    virtual void Clear();
 private:
    Point NextShot(const GameParams& params);
    // updates max ship type
    // returns true if it was changed
    bool UpdateLargestRemainingShip(const GameParams& params);
    ShipType_t FindLargestRemainingShip(const GameParams& params) const;
    Point GetDiagonalTop(Diagonal_t diagonal, const GameParams& params) const;
    Diagonal_t GetNextDiagonal(Diagonal_t diagonal, Diagonal_t dif) const;
    Diagonal_t GetDiagonalByPoint(Point p) const;
    Point GetNextOnDiagonal(Point p) const;
    bool HasNextOnDiagonal(const GameParams& params, Point p) const;
 private:
    bool cleared_ = true;
    ShipType_t cur_ship_type_;
    PotentialShip potential_ship_;
    Point last_shot_;
    Point last_diagonal_shot_;
    Diagonal_t cur_diagonal_;
};

}
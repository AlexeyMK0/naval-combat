#include "DiagonalShooter.h"

#include "SparseEnemyField.h"

namespace BattleShip {

const Point DiagonalShooter::kStartPoint = Point(0, 0);

std::shared_ptr<EnemyField> DiagonalShooter::CreatePreferedField() const {
    return std::shared_ptr<EnemyField>(new SparseEnemyField);
}

Point DiagonalShooter::Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params) {
    if (cleared_) {
        cleared_ = false;
        return last_diagonal_shot_ = last_shot_ = kStartPoint;
    }
    Point target;
    if (potential_ship_.HasPotentialCells()) {
        do {
            target = potential_ship_.PopPotentialCell();
        } while(enemy_field->GetCellType(target) != CellType::kUnknown);
    } else {
        target = NextShot(params);
        if (cur_ship_type_ == 0) {
            return target;
        }
        while (enemy_field->GetCellType(target) != CellType::kUnknown) {
            last_diagonal_shot_ = target;
            target = NextShot(params);
        }
        last_diagonal_shot_ = target;
    }
    return last_shot_ = target;
}

void DiagonalShooter::SetShotResult(ShotResult shot_result, const GameParams& params) {
    switch (shot_result)
    {
    case ShotResult::kHit:
        potential_ship_.AddCell(last_shot_, params);
        break;
    case ShotResult::kKilled:
        potential_ship_.Clear();
        break;
    default:
        break;
    }
}

void DiagonalShooter::Clear() {
    potential_ship_.Clear();
    cur_ship_type_ = 0;
    last_diagonal_shot_ = last_shot_ = kStartPoint;
    cur_diagonal_ = GetDiagonalByPoint(last_shot_);
    cleared_ = true;
}


Point DiagonalShooter::NextShot(const GameParams& params) {
    if (UpdateLargestRemainingShip(params)) {
        cur_diagonal_ = GetDiagonalByPoint(kStartPoint);
        return kStartPoint;
    }
    if (cur_ship_type_ == 0) {
        return kStartPoint;
    }
    if (HasNextOnDiagonal(params, last_diagonal_shot_)) {
        return GetNextOnDiagonal(last_diagonal_shot_);
    }
    cur_diagonal_ = GetNextDiagonal(cur_diagonal_, cur_ship_type_);
    return GetDiagonalTop(cur_diagonal_, params);
}

bool DiagonalShooter::UpdateLargestRemainingShip(const GameParams& params) {
    ShipType_t max_ship_remaining = FindLargestRemainingShip(params);
    if (max_ship_remaining != cur_ship_type_) {
        cur_ship_type_ = max_ship_remaining;
        return true;
    }
    return false;
}

ShipType_t DiagonalShooter::FindLargestRemainingShip(const GameParams& params) const {
    ShipType_t largest_ship_type = 0;
    for (ShipType_t i = 0; i < params.enemy_ships_remains.size(); ++i) {
        if (params.enemy_ships_remains[i] != 0) {
            largest_ship_type = i + 1;
        }
    }
    return largest_ship_type;
}

Point DiagonalShooter::GetDiagonalTop(Diagonal_t diagonal, const GameParams& params) const {
    Point diagonal_top { diagonal, 0 };
    if (diagonal >= params.width) {
        diagonal_top = Point(params.width - 1, diagonal + 1 - params.width);
    }
    return diagonal_top;
}

DiagonalShooter::Diagonal_t DiagonalShooter::GetNextDiagonal(Diagonal_t diagonal, Diagonal_t dif) const {
    return diagonal + dif;
}

DiagonalShooter::Diagonal_t DiagonalShooter::GetDiagonalByPoint(Point p) const {
    return p.x + p.y;
}

Point DiagonalShooter::GetNextOnDiagonal(Point p) const {
    return {p.x - 1, p.y + 1};
}

bool DiagonalShooter::HasNextOnDiagonal(const GameParams& params, Point p) const {
    return p.x != 0 && p.y != params.height - 1;
}

}
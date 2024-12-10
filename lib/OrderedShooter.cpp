#include "OrderedShooter.h"

#include "SparseEnemyField.h"

namespace BattleShip {

std::shared_ptr<EnemyField> OrderedShooter::CreatePreferedField() const {
    return std::shared_ptr<EnemyField>(new SparseEnemyField());
}

Point OrderedShooter::Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params) {
    if (enemy_field->GetCellType(next_shot) == CellType::kUnknown) {
        return next_shot;
    }
    next_shot = FirstUnknown(*enemy_field, next_shot, params);
    return next_shot;
}

void OrderedShooter::SetShotResult(ShotResult shot_result, const GameParams& params) {}

void OrderedShooter::Clear() {
    next_shot = kStartPos;
}

Point OrderedShooter::FirstUnknown(const EnemyField& field, Point start_pos, const GameParams& params) {
    while (field.GetCellType(start_pos) != CellType::kUnknown) {
        start_pos = NextCell(start_pos, params);
    }
    return start_pos;
}

Point OrderedShooter::NextCell(Point p, const GameParams& params) {
    ++p.x;
    if (p.x == params.width) {
        ++p.y;
        p.x = 0;
    }
    return p;
}

}
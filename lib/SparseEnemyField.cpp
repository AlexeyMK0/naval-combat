#include "SparseEnemyField.h"

namespace BattleShip {

CellType SparseEnemyField::GetCellType(Point p) const {
    auto point_iter = field_.find(p);
    if (point_iter == field_.end()) {
        return CellType::kUnknown;
    }
    return point_iter->second;
}

void SparseEnemyField::SetCellType(Point p, CellType cell_type) {
    field_[p] = cell_type;
}

void SparseEnemyField::Clear() {
    field_.clear();
}

}
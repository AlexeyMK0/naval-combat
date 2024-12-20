#pragma once

#include "EnemyField.h"

#include <map>

namespace BattleShip {

class SparseEnemyField : public EnemyField {
 public:
    SparseEnemyField() = default;
    virtual ~SparseEnemyField() override = default;

    virtual CellType GetCellType(Point p) const override;
    virtual void SetCellType(Point p, CellType cell_type) override;
    virtual void Clear() override;
 protected:
    std::map<Point, CellType> field_;
};

}
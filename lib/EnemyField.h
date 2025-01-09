#pragma once

#include <cstdint>

#include "GameData.h"

namespace BattleShip {

enum class CellType : uint8_t {
    kUnknown = 0,
    kEmpty,
    kShip,
};

class EnemyField {
 public:
    virtual ~EnemyField() = default;
    EnemyField(const EnemyField& other) = delete;
    EnemyField& operator=(const EnemyField& other) = delete;
    virtual CellType GetCellType(Point p) const = 0;
    virtual void SetCellType(Point p, CellType cell_type) = 0;
    virtual void Clear() = 0;
 protected:
    EnemyField() = default;
};

}
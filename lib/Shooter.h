#pragma once

#include <memory>

#include "EnemyField.h"

namespace BattleShip {

class Shooter {
 public:
   virtual ~Shooter() = default;
   Shooter(const Shooter& other) = delete;
   Shooter& operator=(const Shooter& other) = delete;
   virtual std::shared_ptr<EnemyField> CreatePreferedField() const = 0;
   virtual Point Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params) = 0;
   virtual void SetShotResult(ShotResult shot_result, const GameParams& params) = 0;
   virtual void Clear() = 0;
 protected:
   Shooter() = default;
};

}
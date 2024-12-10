#pragma once

#include "Shooter.h"

namespace BattleShip {

class OrderedShooter final : public Shooter {
 public:
   OrderedShooter() = default;
   virtual ~OrderedShooter() override = default;
   virtual std::shared_ptr<EnemyField> CreatePreferedField() const override;
   virtual Point Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params) override;
   virtual void SetShotResult(ShotResult shot_result, const GameParams& params) override;
   virtual void Clear() override;
 private:
    Point FirstUnknown(const EnemyField& field, Point start_pos, const GameParams& params);
    Point NextCell(Point p, const GameParams& params);
 private:
    Point next_shot;
};

}
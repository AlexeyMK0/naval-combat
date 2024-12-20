#pragma once

#include "Shooter.h"

#include "PotentialShip.h"

namespace BattleShip {

class RandomShooter : public Shooter {
 public:
    RandomShooter() = default;
    virtual std::shared_ptr<EnemyField> CreatePreferedField() const override;
    virtual Point Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params) override;
    virtual void SetShotResult(ShotResult shot_result, const GameParams& params) override;

    virtual void Clear() override;
 private:
    PotentialShip potential_ship_;
    Point last_shot_;
};

}
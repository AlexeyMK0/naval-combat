#pragma once

#include "GameData.h"
#include "EnemyField.h"
#include "ShipContainer.h"
#include "Shooter.h"
#include "ShipSetter.h"

namespace BattleShip {

class Strategy final {
 public:
    Strategy(std::shared_ptr<Shooter> shooter_ptr, std::shared_ptr<ShipSetter> ship_setter);
    ~Strategy() = default;
    void Clear();
    void SetPreferedParams(const GameParams& params);
    GameParams GetPreferedParams() const;
    std::shared_ptr<EnemyField> GetPreferedField() const;
    void SetShips(const GameParams& game_params, ShipContainer& container);
    void SetShotResult(const GameParams& game_params, const Point& last_shot, ShotResult shot_result);
    Point Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& game_params);
 private:
    std::shared_ptr<Shooter> shooter_ = nullptr;
    std::shared_ptr<ShipSetter> ship_setter_ = nullptr;
    GameParams prefered_params_;
};

}
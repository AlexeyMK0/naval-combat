#pragma once

#include "GameData.h"
#include "EnemyField.h"
#include "ShipContainer.h"
#include "Shooter.h"
#include "ShipSetter.h"

namespace BattleShip {

class Strategy final {
 public:
    // virtual ~Strategy() = default;
    // virtual GameParams GetPreferedParams() const = 0;
    // virtual std::shared_ptr<EnemyField> GetPreferedField() const = 0;
    // virtual void SetShips(const GameParams& game_params_, ShipContainer& container) = 0;
    
    // virtual Point Shot(const std::shared_ptr<const EnemyField> enemy_field) = 0;

    Strategy(std::shared_ptr<Shooter> shooter_ptr, std::shared_ptr<ShipSetter> ship_setter);
    ~Strategy() = default;
    void Clear();
    void SetPreferedParams(const GameParams& params);
   //  void SetPreferedField(std::shared_ptr<EnemyField> prefered_enemy_field);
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
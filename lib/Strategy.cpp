#include "Strategy.h"

namespace BattleShip {

Strategy::Strategy(std::shared_ptr<Shooter> shooter_ptr, std::shared_ptr<ShipSetter> ship_setter)
    : shooter_(shooter_ptr)
    , ship_setter_(ship_setter)
{
    prefered_params_.height = kDefaultGameParams.height;
    prefered_params_.width = kDefaultGameParams.width;
    prefered_params_.enemy_ships_remains = 
        std::vector<uint64_t>(kDefaultGameParams.enemy_ships_remains);
}

void Strategy::Clear() {
    shooter_->Clear();
    ship_setter_->Clear();
}


void Strategy::SetPreferedParams(const GameParams& params) {
    prefered_params_ = params;
}

GameParams Strategy::GetPreferedParams() const {
    return prefered_params_;
}

std::shared_ptr<EnemyField> Strategy::GetPreferedField() const {
    return shooter_->CreatePreferedField();
}

void Strategy::SetShips(const GameParams& game_params_, ShipContainer& container) {
    ship_setter_->SetShips(game_params_, container);
}

void Strategy::SetShotResult(const GameParams& game_params, const Point& last_shot, ShotResult shot_result) {
    shooter_->SetShotResult(shot_result, game_params);
}

Point Strategy::Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& game_params) {
    return shooter_->Shot(enemy_field, game_params);
}

}
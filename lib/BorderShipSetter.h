#pragma once

#include <cstdint>

#include "ShipSetter.h"

namespace BattleShip {

class BorderShipSetter final : public ShipSetter {
 public:
   BorderShipSetter() = default;
   virtual void Clear() override;
   virtual bool SetShips(const GameParams& game_params, ShipContainer& container) const override;
 private:
   int64_t FindMinimumShip(const GameParams& game_params) const;
   Point GetRandomPoint(const GameParams& game_params) const;
   bool RandomlySetShip(uint64_t size, ShipContainer& container, const GameParams& game_params) const;
};

}
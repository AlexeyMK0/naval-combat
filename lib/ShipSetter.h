#pragma once

#include "GameData.h"
#include "ShipContainer.h"

namespace BattleShip {

class ShipSetter {
 public:
   virtual ~ShipSetter() = default;
   ShipSetter(const ShipSetter& other) = delete;
   ShipSetter& operator=(const ShipSetter& other) = delete;
   virtual void Clear() = 0;
   virtual bool SetShips(const GameParams& game_params_, ShipContainer& container) const = 0;
 protected:
   ShipSetter() = default;
};

}
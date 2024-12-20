#include <iostream>

#include "lib/BattleShipGame.h"
#include "lib/OrderedShooter.h"
#include "lib/RandomShooter.h"
#include "lib/BorderShipSetter.h"
#include "lib/CMDHandler.h"


int main() {
    BattleShip::BattleShipGame game;
    std::shared_ptr<BattleShip::Shooter> shoter_ptr1(new BattleShip::OrderedShooter());
    std::shared_ptr<BattleShip::ShipSetter> setter_ptr1(new BattleShip::BorderShipSetter());
    std::shared_ptr<BattleShip::Strategy> strategy_ptr1(new BattleShip::Strategy(shoter_ptr1, setter_ptr1));

    std::shared_ptr<BattleShip::Shooter> shoter_ptr2(new BattleShip::RandomShooter());
    std::shared_ptr<BattleShip::ShipSetter> setter_ptr2(new BattleShip::BorderShipSetter());
    std::shared_ptr<BattleShip::Strategy> strategy_ptr2(new BattleShip::Strategy(shoter_ptr2, setter_ptr2));

    game.AddNewStrategy(strategy_ptr1, "ordered");
    game.AddNewStrategy(strategy_ptr2, "custom");
    CMDHandler cmd_handler;
    while (cmd_handler.ReadNextCommand(game));
}
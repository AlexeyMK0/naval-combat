#include <iostream>

#include "lib/BattleShipGame.h"
#include "lib/OrderedShooter.h"
#include "lib/RandomShooter.h"
#include "lib/DiagonalShooter.h"
#include "lib/BorderShipSetter.h"
#include "lib/CMDHandler.h"

#ifdef DEBUG
void PrintParams(const BattleShip::GameParams& params, const std::string& name = "") {
    std::cout << "--------" << name << "--------\n";
    std::cout << "Width: " << params.width << "\n";
    std::cout << "Heigth: " << params.height << "\n";
    for (BattleShip::ShipType_t type = 0; type < params.enemy_ships_remains.size(); ++type) {
        std::cout << "Count " << type + 1 << ": " << params.enemy_ships_remains[type] << "\n";
    }
    std::cout << "----------------";
    for (int i = 0; i < name.size(); ++i) {
        std::cout << '-';
    }
    std::cout << "\n";
}
void PrintParams(const BattleShip::BattleShipGame& game, const std::string& name = "") {
    std::cout << "--------" << name << "--------\n";
    std::cout << "Width: " << game.GetWidth() << "\n";
    std::cout << "Heigth: " << game.GetHeight() << "\n";
    auto ship_counter = game.GetParams().enemy_ships_remains;
    for (BattleShip::ShipType_t type = 0; type < ship_counter.size(); ++type) {
        std::cout << "Count " << type + 1 << ": " << ship_counter[type] << "\n";
    }
    std::cout << "----------------";
    for (int i = 0; i < name.size(); ++i) {
        std::cout << '-';
    }
    std::cout << "\n";
}
#endif

int main() {
    BattleShip::BattleShipGame game;
    std::shared_ptr<BattleShip::Shooter> shooter_ptr1(new BattleShip::OrderedShooter());
    std::shared_ptr<BattleShip::ShipSetter> setter_ptr1(new BattleShip::BorderShipSetter());
    std::shared_ptr<BattleShip::Strategy> strategy_ptr1(new BattleShip::Strategy(shooter_ptr1, setter_ptr1));

    std::shared_ptr<BattleShip::Shooter> shooter_ptr2(new BattleShip::DiagonalShooter());
    std::shared_ptr<BattleShip::ShipSetter> setter_ptr2(new BattleShip::BorderShipSetter());
    std::shared_ptr<BattleShip::Strategy> strategy_ptr2(new BattleShip::Strategy(shooter_ptr2, setter_ptr2));

    game.AddNewStrategy(strategy_ptr2, "custom");
    game.AddNewStrategy(strategy_ptr1, "ordered");
    CMDHandler cmd_handler;
    while (cmd_handler.ReadNextCommand(game));
}
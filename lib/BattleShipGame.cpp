#include "BattleShipGame.h"

#include <fstream>
#include <iostream>
#include <sstream>

namespace BattleShip {

const std::string BattleShipGame::kDefaultStrategyName = "custom";


BattleShipGame::BattleShipGame() {
    fleet_ = ShipContainer();
    current_strategy_ = nullptr;
    start_params_.enemy_ships_remains = std::vector<uint64_t>(kShipTypesCount, 0);
    params_ = start_params_;
}

bool BattleShipGame::AddNewStrategy(std::shared_ptr<Strategy> ptr, const std::string& name) {
    if (strategies_.find(name) != strategies_.end()) {
        return false;
    }
    strategies_[name] = std::shared_ptr<Strategy>(ptr);
    if (current_strategy_ == nullptr) {
        // std::cout << "set strategy " << name << "\n";
        current_strategy_ = strategies_[name];
    }
    return true;
}


bool BattleShipGame::Ping() const {
    return true;
}

bool BattleShipGame::Exit() {
    finished_ = true;
    return true;
}

bool BattleShipGame::Create(GameMode game_mode) {
    if (game_mode == GameMode::kMaster) {
        return CreateMaster();
    }
    return true;
}

bool BattleShipGame::Start() {
    finished_ = false;
    params_ = start_params_;
    enemy_field_ = current_strategy_->GetPreferedField();
    enemy_field_->Clear();
    current_strategy_->Clear();
    if (!ships_loaded_) {
        fleet_.Clear();
        current_strategy_->SetShips(start_params_, fleet_);
    }
    ships_loaded_ = false;
    return true;
}

bool BattleShipGame::Stop() {
    finished_ = true;
    return true;
}

bool BattleShipGame::SetWidth(uint64_t width) {
    if (!finished_) {
        // std::cout << "Error: Cannot set width until game is finished\n";
        return false;
    }
    std::swap(params_.width, width);
    if (!ValidateFieldSize(params_)) {
        std::swap(params_.width, width);
        return false;
    }
    start_params_.width = params_.width;
    params_ = start_params_;
    return true;
}

uint64_t BattleShipGame::GetWidth() const {
    return params_.width;
}

bool BattleShipGame::SetHeigth(uint64_t heigth) {
    if (!finished_) {
        // std::cout << "Error: Cannot set heigth until game is finished\n";
        return false;
    }
    std::swap(params_.height, heigth);
    if (!ValidateFieldSize(params_)) {
        std::swap(params_.height, heigth);
        return false;
    }
    start_params_.height = params_.height;
    params_ = start_params_;
    return true;
} 

uint64_t BattleShipGame::GetHeigth() const {
    return params_.height;
}

bool BattleShipGame::SetCount(ShipType_t type, uint64_t count) {
    if (!finished_) {
        // std::cout << "Error: Cannot set count until game is finished\n";
        return false;
    }
    std::cout << "Start set count\n";
    std::cout << "Type: " << type << "\n"; 
    std::swap(start_params_.enemy_ships_remains[type], count);
    std::cout << "Made first swap\n";
    if (!ValidateFieldSize(params_)) {
        std::swap(start_params_.enemy_ships_remains[type], count);
        return false;
    }
    std::cout << "Field size is ok\n";
    params_ = start_params_;
    std::cout << "end of set count\n";
    return true;
}

uint64_t BattleShipGame::GetCount(ShipType_t type) const {
    return start_params_.enemy_ships_remains[type - 1];
}

bool BattleShipGame::SetStrategy(const std::string& strategy_name) {
    const auto& strategy_it = strategies_.find(strategy_name);
    if (strategy_it == strategies_.end()) {
        return false;
    }
    current_strategy_ = strategy_it->second;
    if (enemy_field_ == nullptr) {
        enemy_field_ = current_strategy_->GetPreferedField();
    }
    return true;
}

std::string BattleShipGame::GetAvailableStrategies() const {
    std::string ans;
    bool is_first = true;
    for (const auto& [key, val] : strategies_) {
        if (!is_first) {
            ans += "\n";
        }
        ans += key;
        is_first = false;
    }
    return ans;
}

ShotResult BattleShipGame::Shot(Point p) {
    ShotResult shot_result = fleet_.Shot(p);
    UpdateGameStatus();
    return shot_result;
}

Point BattleShipGame::Shot() {
    last_shot_ = current_strategy_->Shot(enemy_field_, params_);
    return last_shot_;
}

bool BattleShipGame::SetResult(ShotResult result) {
    if (enemy_field_->GetCellType(last_shot_) != CellType::kUnknown) {
        return true;
    }
    switch(result) {
        case ShotResult::kMiss:
            enemy_field_->SetCellType(last_shot_, CellType::kEmpty);
            break;
        case ShotResult::kHit:
            enemy_field_->SetCellType(last_shot_, CellType::kShip);
            current_strategy_->SetShotResult(params_, last_shot_, ShotResult::kHit);
            break;
        case ShotResult::kKilled: {
            enemy_field_->SetCellType(last_shot_, CellType::kShip);
            Ship killed_ship = DetectKilledShipType(last_shot_);
            current_strategy_->SetShotResult(params_, last_shot_, ShotResult::kKilled);
            MarkSpaceAroundShip(killed_ship);
            --params_.enemy_ships_remains[killed_ship.length - 1];
            UpdateGameStatus();
            break;
        }
        default:
            return false;
    }
    return true;
}

bool BattleShipGame::Finished() const {
    return finished_;
}

bool BattleShipGame::Win() const {
    if (!finished_) {
        return false;
    }
    return CheckWin();
}

bool BattleShipGame::Lose() const {
    if (!finished_) {
        return false;
    }
    return CheckLose();
}

bool BattleShipGame::Dump(const std::string& path) const {
    const std::vector<Ship>& ships = fleet_.GetShips();
    std::ofstream fout(path);
    fout << start_params_.width << " " << start_params_.height << "\n";
    for (const auto& ship : ships) {
        fout << ship << "\n";
    }
    fout.close();
    return true;
}

bool BattleShipGame::Load(const std::string& path) {
    if (!finished_) {
        std::cout << "Error: Cannot load until game is finished!\n";
        return false;
    }
    std::ifstream fin;
    fin.open(path);
    if (!fin.is_open()) {
        std::cout << "Error: File not found! " << path << "\n";
        return false;
    }

    fleet_.Clear();
    fin >> start_params_.width >> start_params_.height;
    start_params_.enemy_ships_remains.assign(kShipTypesCount, 0);
    Ship ship;
    while (fin >> ship) {
        fleet_.AddShip(ship, start_params_);
        ++start_params_.enemy_ships_remains[ship.length - 1];
    }
    params_ = start_params_;
    ships_loaded_ = true;
    return true;
}

std::vector<Ship> BattleShipGame::GetRemainingCPUShips() const {
    std::vector<Ship> ans;
    const auto& all_ships = fleet_.GetShips();
    for (const auto& ship : all_ships) {
        if (ship.hp > 0) {
            ans.push_back(ship);
        }
    }
    return ans;
}


bool BattleShipGame::CreateMaster() {
    if (current_strategy_ == nullptr) {
        return false;
    }
    start_params_ = current_strategy_->GetPreferedParams();
    // std::cout << "set width " << start_params_.width << std::endl;
    // std::cout << "set heigth " << start_params_.width << std::endl;
    // for (ShipType_t i = 0; i < kShipTypesCount; ++i) {
    //     std::cout << "set count " << i + 1 << " " << start_params_.enemy_ships_remains[i] << std::endl;
    // }
    ships_loaded_ = false;
    return true;
    // return start_params_;
}

bool BattleShipGame::CheckLose() const {
    for (ShipType_t i = 0; i < kShipTypesCount; ++i) {
        if (fleet_.GetKilledCounter(i) != start_params_.enemy_ships_remains[i]) {
            return false;
        }
    }
    // std::cout << "lose\n";
    return true;
}

bool BattleShipGame::CheckWin() const {
    for (int i = 0; i < kShipTypesCount; ++i) {
        if (params_.enemy_ships_remains[i] != 0) {
            return false;
        }
    }
    return true;
}

void BattleShipGame::UpdateGameStatus() {
    finished_ = CheckLose() || CheckWin();
}

Ship BattleShipGame::DetectKilledShipType(Point last_shot) {
    ShipType_t type = 0;
    Point left_up_ship_sell = GetLeftUpShipCell(last_shot);
    Point right_bottom_ship_cell = GetRightBottomShipCell(last_shot);
    type = std::max(right_bottom_ship_cell.x - left_up_ship_sell.x, 
        right_bottom_ship_cell.y - left_up_ship_sell.y);
    bool is_vertical = (left_up_ship_sell.x == right_bottom_ship_cell.x);
    return Ship(left_up_ship_sell, type + 1, is_vertical);
}

Point BattleShipGame::GetRightBottomShipCell(Point ship_cell) const {
    Point potential_ship_cell = ship_cell;
    Point right_bottom_ship_cell = ship_cell;
    while (enemy_field_->GetCellType(potential_ship_cell) == CellType::kShip) {
        right_bottom_ship_cell.x = potential_ship_cell.x;
        ++potential_ship_cell.x;
    }

    potential_ship_cell = ship_cell;
    while (enemy_field_->GetCellType(potential_ship_cell) == CellType::kShip) {
        right_bottom_ship_cell.y = potential_ship_cell.y;
        ++potential_ship_cell.y;
    }
    return right_bottom_ship_cell;
}

Point BattleShipGame::GetLeftUpShipCell(Point ship_cell) const {
    Point left_up_ship_sell = ship_cell;
    Point potential_ship_cell = ship_cell;
    while (enemy_field_->GetCellType(potential_ship_cell) == CellType::kShip) {
        left_up_ship_sell.x = potential_ship_cell.x;
        --potential_ship_cell.x;
    }

    potential_ship_cell = ship_cell;
    while (enemy_field_->GetCellType(potential_ship_cell) == CellType::kShip) {
        left_up_ship_sell.y = std::min(left_up_ship_sell.y, potential_ship_cell.y);
        --potential_ship_cell.y;
    }
    return left_up_ship_sell;
}

void BattleShipGame::MarkSpaceAroundShip(const Ship& ship) {
    const uint64_t ship_width = GetShipWidth(ship);
    const uint64_t ship_heigth = GetShipHeigth(ship);
    if (ship.pos.x != 0) {
        Point cur_pos = ship.pos - Point(1, 0);
        for (uint64_t i = 0; i < ship_heigth; ++i, ++cur_pos.y) {
            enemy_field_->SetCellType(cur_pos, CellType::kEmpty);
        }
    }
    if (ship.pos.y != 0) {
        Point cur_pos = ship.pos - Point(0, 1);
        for (uint64_t i = 0; i < ship_width; ++i, ++cur_pos.x) {
            enemy_field_->SetCellType(cur_pos, CellType::kEmpty);
        }
    }
    // overflow checking
    if (ship.pos.x < ship.pos.x + ship_width) {
        Point cur_pos = ship.pos + Point(ship_width, 0);
        for (uint64_t i = 0; i < ship_heigth; ++i, ++cur_pos.y) {
            enemy_field_->SetCellType(cur_pos, CellType::kEmpty);
        }
    }
    if (ship.pos.y < ship.pos.y + ship_heigth) {
        Point cur_pos = ship.pos + Point(0, ship_heigth);
        for (uint64_t i = 0; i < ship_width; ++i, ++cur_pos.x) {
            enemy_field_->SetCellType(cur_pos, CellType::kEmpty);
        }
    }
    if (ship.pos != Point(0, 0)) {
        enemy_field_->SetCellType(ship.pos - Point(1, 1),
            CellType::kEmpty);
    }
    if (ship.pos.x - 1 < ship.pos.x && ship.pos.y < ship.pos.y + ship_heigth) {
        Point cur_pos = ship.pos + Point(0, ship_heigth) - Point(1, 0);
        enemy_field_->SetCellType(ship.pos + Point(0, ship_heigth) - Point(1, 0),
            CellType::kEmpty);
    }
    if (ship.pos.x < ship.pos.x + ship_width && ship.pos.y < ship.pos.y + ship_heigth) {
        enemy_field_->SetCellType(ship.pos + Point(ship_width, ship_heigth),
            CellType::kEmpty);
    }
    if (ship.pos.x < ship.pos.x + ship_width && ship.pos.y - 1 < ship.pos.y) {
        enemy_field_->SetCellType(ship.pos + Point(ship_width, 0) - Point(0, 1),
            CellType::kEmpty);
    }
}

}
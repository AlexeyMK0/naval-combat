#include "BattleShipGame.h"

const std::string BattleShipGame::kOkString = "ok";
const std::string BattleShipGame::kDefaultStrategyName = "custom";
const std::string BattleShipGame::kPingAnswer = "pong";


BattleShipGame::BattleShipGame();

bool BattleShipGame::ReadNextCommand();

bool BattleShipGame::AddNewStrategy(Strategy* ptr, const std::string& name);


std::string BattleShipGame::Ping() const {
    return kPingAnswer;
}

std::string BattleShipGame::Exit();

std::string BattleShipGame::Create(const std::string& mode);

std::string BattleShipGame::Start();

std::string BattleShipGame::Stop();

std::string BattleShipGame::SetWidth(uint64_t n);

uint64_t BattleShipGame::GetWidth() const {
    return params_.width;
}

std::string BattleShipGame::SetHeigth(uint64_t n);

uint64_t BattleShipGame::GetHeigth() const {
    return params_.height;
}

std::string BattleShipGame::SetCount(int type, uint64_t count);

uint64_t BattleShipGame::GetCount(int type) const {
    return params_.ship_max_count[type - 1];
}

std::string BattleShipGame::SetStrategy(const std::string& strategy_name);

std::string BattleShipGame::Shot(uint64_t x, uint64_t y);

std::pair<uint64_t, uint64_t> BattleShipGame::Shot();

std::string BattleShipGame::SetResult(const std::string& result);

bool BattleShipGame::Finished() const;

bool BattleShipGame::Win() const;

bool BattleShipGame::Lose() const;

std::string BattleShipGame::Dump(const std::string& Path) const;

std::string BattleShipGame::Load(const std::string& Path);


void BattleShipGame::UpdateStrategy();

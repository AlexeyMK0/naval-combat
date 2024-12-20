#pragma once

#include <iostream>
#include <unordered_map>
#include <vector>
#include <memory>

#include "Strategy.h"
#include "EnemyField.h"
#include "GameData.h"
#include "ShipContainer.h"

namespace BattleShip {

enum class GameMode : uint8_t {
  kSlave = 0,
  kMaster
};

class BattleShipGame final {
  static const std::string kDefaultStrategyName;

  static const ShipType_t kShipTypesCount = 4;
 public:
  BattleShipGame();
  bool AddNewStrategy(std::shared_ptr<Strategy>ptr, const std::string& name);
 public:
  bool Ping() const;
  bool Exit();
  bool Create(GameMode game_mode);
  bool Start();
  bool Stop();
  bool SetWidth(uint64_t n);
  uint64_t GetWidth() const;
  bool SetHeigth(uint64_t n);
  uint64_t GetHeigth() const;
  bool SetCount(ShipType_t type, uint64_t count);
  uint64_t GetCount(ShipType_t type) const;
  bool SetStrategy(const std::string& strategy_name);
  ShotResult Shot(Point p);
  Point Shot();
  bool SetResult(ShotResult result);
  bool Finished() const;
  bool Win() const;
  bool Lose() const;
  bool Dump(const std::string& path) const;
  bool Load(const std::string& path);
  const GameParams& GetParams() const { return start_params_; }

  std::string GetAvailableStrategies() const;
  std::vector<Ship> GetRemainingCPUShips() const;
 private:
  bool CreateMaster();
  bool CheckLose() const;
  bool CheckWin() const;
  bool ValidateFieldSize(const GameParams& params) { return true; }
  // void UpdateStrategy();
  void UpdateGameStatus();
  Ship DetectKilledShipType(Point last_shot);
  Point GetRightBottomShipCell(Point ship_cell) const;
  Point GetLeftUpShipCell(Point ship_cell) const;
  void MarkSpaceAroundShip(const Ship& ship);
 private:
  bool finished_ = true;
  bool ships_loaded_ = false;
  GameParams start_params_;
  GameParams params_;
  ShipContainer fleet_;
  std::shared_ptr<EnemyField> enemy_field_ = nullptr;
  Point last_shot_;
  std::unordered_map<std::string, std::shared_ptr<Strategy>> strategies_;
  std::shared_ptr<Strategy> current_strategy_ = nullptr;
};

}
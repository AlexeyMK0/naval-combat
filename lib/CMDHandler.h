#include "BattleShipGame.h"

namespace Commands {
  extern const std::string kHeight;
  extern const std::string kWidth;
  extern const std::string kStrategy;
  extern const std::string kCount;
  extern const std::string kResult;
  extern const std::string kExit;
  extern const std::string kPing;
  extern const std::string kSet;
  extern const std::string kGet;
  extern const std::string kStart;
  extern const std::string kStop;
  extern const std::string kShot;
  extern const std::string kFinished;
  extern const std::string kWin;
  extern const std::string kLose;
  extern const std::string kCreate;
  extern const std::string kDump;
  extern const std::string kLoad;
  
  extern const std::string kStrategies;
  extern const std::string kRemains;
  extern const std::string kAmogus;

}

namespace Answers {
  extern const std::string kOkString;
  extern const std::string kYesString;
  extern const std::string kNoString;
  extern const std::string kFailedString;
  extern const std::string kPingAnswer;
  extern const std::string kShotMissAnswer;
  extern const std::string kShotHitAnswer;
  extern const std::string kShotKilledAnswer;
  extern const std::string kModeMaster;
  extern const std::string kModeSlave;
}

class CMDHandler {
    using Game = BattleShip::BattleShipGame;
 public:
    bool ReadNextCommand(Game& game);
 private:
  static std::string ShotResultToString(BattleShip::ShotResult shot_result);
  static std::pair<bool, BattleShip::ShotResult> StringToShotResult(const std::string& str);
  static std::pair<bool, BattleShip::GameMode> StringToGameMode(const std::string& str);
  std::string ProcessSetCommand(const std::vector<std::string>& command, Game& game);
  std::string ProcessGetCommand(const std::vector<std::string>& command, Game& game);
  std::string ProcessOneWordCommand(const std::vector<std::string>& command, Game& game);
  std::string ProcessComplexCommand(const std::vector<std::string>& command, Game& game);
  void PrintSetParamsCommands(const BattleShip::GameParams& params);
  void PrintAmogus();
};
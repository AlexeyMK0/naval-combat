#include <iostream>
#include <unordered_map>
#include <vector>
#include <memory>

#include "Strategy.h"
#include "BotField.h"
#include "EnemyField.h"

class BattleShipGame final {
    struct GameData {
        uint64_t height;
        uint64_t width;
        std::vector<uint64_t> ship_max_count;
    };

    static const std::string kOkString;
    static const std::string kDefaultStrategyName;
    static const std::string kPingAnswer;
    static const int kShipTypesCount = 4;
 public:
    BattleShipGame();
    bool ReadNextCommand();
    bool AddNewStrategy(Strategy* ptr, const std::string& name);
 private:
    std::string Ping() const;
    std::string Exit();
    std::string Create(const std::string& mode);
    std::string Start();
    std::string Stop();
    std::string SetWidth(uint64_t n);
    uint64_t GetWidth() const;
    std::string SetHeigth(uint64_t n);
    uint64_t GetHeigth() const;
    std::string SetCount(int type, uint64_t count);
    uint64_t GetCount(int type) const;
    std::string SetStrategy(const std::string& strategy_name);
    std::string Shot(uint64_t x, uint64_t y);
    std::pair<uint64_t, uint64_t> Shot();
    std::string SetResult(const std::string& result);
    bool Finished() const;
    bool Win() const;
    bool Lose() const;
    std::string Dump(const std::string& Path) const;
    std::string Load(const std::string& Path);
 private:
    void UpdateStrategy();
 private:
    GameData start_params_;
    GameData params_;
    BotField bot_field_;
    EnemyField enemy_field_;
    std::unordered_map<std::string, std::unique_ptr<Strategy>> strategies_;
    std::string current_strategy_ = kDefaultStrategyName;
};
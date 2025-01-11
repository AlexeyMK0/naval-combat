#include "CMDHandler.h"

#include <sstream>


const std::string Commands::kHeight = "height";
const std::string Commands::kWidth = "width";
const std::string Commands::kStrategy = "strategy";
const std::string Commands::kExit = "exit";
const std::string Commands::kPing = "ping";
const std::string Commands::kSet = "set";
const std::string Commands::kGet = "get";
const std::string Commands::kCreate = "create";
const std::string Commands::kCount = "count";
const std::string Commands::kResult = "result";
const std::string Commands::kStart = "start";
const std::string Commands::kStop = "stop";
const std::string Commands::kShot = "shot";
const std::string Commands::kFinished = "finished";
const std::string Commands::kWin = "win";
const std::string Commands::kLose = "lose";
const std::string Commands::kDump = "dump";
const std::string Commands::kLoad = "load";

const std::string Commands::kStrategies = "strategies";
const std::string Commands::kRemains = "remains";
const std::string Commands::kAmogus = "amogus";

const std::string Answers::kOkString = "ok";
const std::string Answers::kYesString = "yes";
const std::string Answers::kNoString = "no";
const std::string Answers::kFailedString = "failed";
const std::string Answers::kPingAnswer = "pong";
const std::string Answers::kShotMissAnswer = "miss";
const std::string Answers::kShotHitAnswer = "hit";
const std::string Answers::kShotKilledAnswer = "kill";
const std::string Answers::kModeMaster = "master";
const std::string Answers::kModeSlave = "slave";

std::string JoinShips(const std::vector<BattleShip::Ship>& vec, const std::string& sep = "\n") {
    std::string s = "";
    bool is_first = true;    
    for (const BattleShip::Ship& ship : vec) {
        if (!is_first) {
            s += sep;
        }
        s += BattleShip::ToString(ship);
        is_first = false;
    }
    return s;
}

// returns false if need to exit
bool CMDHandler::ReadNextCommand(Game& game) {
    std::string line;
    getline(std::cin, line);
    if (line == Commands::kExit) {
        std::cout << Answers::kOkString << "\n";
        return false;
    }
    std::stringstream str;
    str << line;
    std::vector<std::string> command;
    std::string cur_word;
    while (str >> cur_word) {
        command.push_back(cur_word);
    }
    if (command.empty()) {
        return true;
    }
    if (command[0] == Commands::kSet) {
        cur_word = ProcessSetCommand(command, game);
    } else if (command[0] == Commands::kGet) {
        cur_word = ProcessGetCommand(command, game);
    } else if (command.size() == 1) {
        cur_word = ProcessOneWordCommand(command, game);
    } else {
        cur_word = ProcessComplexCommand(command, game);
    }
    std::cout << cur_word << "\n";
    return true;
}


std::string CMDHandler::ShotResultToString(BattleShip::ShotResult shot_result) {
    switch (shot_result)
    {
    case BattleShip::ShotResult::kMiss:
        return Answers::kShotMissAnswer;
    case BattleShip::ShotResult::kHit:
    case BattleShip::ShotResult::kHitCell:
        return Answers::kShotHitAnswer;
    case BattleShip::ShotResult::kKilled:
    case BattleShip::ShotResult::kDeadShip:
        return Answers::kShotKilledAnswer;
    default:
        return Answers::kFailedString;
    }
}

std::pair<bool, BattleShip::ShotResult> CMDHandler::StringToShotResult(const std::string& str) {
    std::pair<bool, BattleShip::ShotResult> ans;
    ans.first = true;
    if (str == Answers::kShotMissAnswer) {
        ans.second = BattleShip::ShotResult::kMiss;
    } else if (str == Answers::kShotHitAnswer) {
        ans.second = BattleShip::ShotResult::kHit;
    } else if (str == Answers::kShotKilledAnswer) {
        ans.second = BattleShip::ShotResult::kKilled;
    } else {
        ans.first = false;
    }
    return ans;
}

std::pair<bool, BattleShip::GameMode> CMDHandler::StringToGameMode(const std::string& str) {
    std::pair<bool, BattleShip::GameMode> ans;
    ans.first = true;
    if (str == Answers::kModeMaster) {
        ans.second = BattleShip::GameMode::kMaster;
    } else if (str == Answers::kModeSlave) {
        ans.second = BattleShip::GameMode::kSlave;
    } else {
        ans.first = false;
    }
    return ans;
}


std::string CMDHandler::ProcessSetCommand(const std::vector<std::string>& command, Game& game) {
    bool is_ok = true;
    if (command.size() < 3) {
        std::cout << "Wrong command\n";
        return Answers::kFailedString;
    }
    const std::string& param = command[1];
    const std::string& arg = command[2];
    if (param == Commands::kHeight) {
        is_ok &= game.SetHeight(std::stoull(arg));
    } else if (param == Commands::kWidth) {
        is_ok &= game.SetWidth(std::stoull(arg));
    } else if (param == Commands::kStrategy) {
        is_ok &= game.SetStrategy(arg);
    } else if (param == Commands::kResult) {
        auto [validate, shot_result] = StringToShotResult(arg);
        is_ok &= validate && game.SetResult(shot_result);
    } else if (param == Commands::kCount) {
        if (command.size() < 4) {
            std::cout << "Wrong command\n";
            return Answers::kFailedString;
        }
        is_ok &= game.SetCount(std::stoull(arg) - 1, std::stoull(command[3]));
    } else {
        std::cout << "Wrong command\n";
        is_ok = false;
    }
    return (is_ok ? Answers::kOkString : Answers::kFailedString);
}

std::string CMDHandler::ProcessGetCommand(const std::vector<std::string>& command, Game& game) {
    if (command.size() < 2) {
        std::cout << "Wrong command\n";
        return Answers::kFailedString;
    }
    const std::string& param = command[1];
    std::string ans;
    if (param == Commands::kHeight) {
        ans = std::to_string(game.GetHeight());
    } else if (param == Commands::kWidth) {
        ans = std::to_string(game.GetWidth());
    } else if (param == Commands::kCount) {
        if (command.size() < 3) {
            std::cout << "Wrong command\n";
            return Answers::kFailedString;
        }
        ans = std::to_string(game.GetCount(std::stoull(command[2])));
    } else if (param == Commands::kStrategies) {
        ans = game.GetAvailableStrategies();
    } else if (param == Commands::kRemains) {
        ans = JoinShips(game.GetRemainingCPUShips());
    } else {
        // std::cout << "Wrong command\n";
        return Answers::kFailedString;
    }
    return ans;
}

std::string CMDHandler::ProcessOneWordCommand(const std::vector<std::string>& command, Game& game) {
    const std::string& param = command[0];
    std::string ans = Answers::kOkString;
    if (param == Commands::kPing) {
        ans = game.Ping() ? Answers::kPingAnswer : Answers::kFailedString;
    } else if (param == Commands::kExit) {
        game.Exit();
    } else if (param == Commands::kStart) {
        game.Start();
    } else if (param == Commands::kStop) {
        game.Stop();
    } else if (param == Commands::kShot) {
        BattleShip::Point p = game.Shot();
        ans = std::to_string(p.x) + " " + std::to_string(p.y);
    } else if (param == Commands::kFinished) {
        ans = (game.Finished() ? Answers::kYesString : Answers::kNoString);
    } else if (param == Commands::kWin) {
        ans = (game.Win() ? Answers::kYesString : Answers::kNoString);
    } else if (param == Commands::kLose) {
        ans = (game.Lose() ? Answers::kYesString : Answers::kNoString);
    } else if (param == Commands::kAmogus) {
        PrintAmogus();
    } else {
        return Answers::kFailedString;
    }
    return ans;
}

std::string CMDHandler::ProcessComplexCommand(const std::vector<std::string>& command, Game& game) {
    const std::string& param = command[0];
    const std::string& arg = command[1];
    std::string ans = Answers::kOkString;
    bool is_ok = true;
    if (param == Commands::kCreate) {
        auto [validate, game_mode] = StringToGameMode(arg);
        is_ok &= validate && game.Create(game_mode);
        if (game_mode == BattleShip::GameMode::kMaster) {
            // PrintSetParamsCommands(game.GetParams());
        }
    } else if (param == Commands::kShot) {
        BattleShip::Point p;
        p.x = std::stoull(arg);
        p.y = std::stoull(command[2]);
        ans = ShotResultToString(game.Shot(p));
    } else if (param == Commands::kDump) {
        game.Dump(arg);
    } else if (param == Commands::kLoad) {
        game.Load(arg);
    } else {
        return Answers::kFailedString;
    }
    return is_ok ? ans : Answers::kFailedString;
}

void CMDHandler::PrintSetParamsCommands(const BattleShip::GameParams& params) {
    std::cout << Commands::kSet << " " << Commands::kWidth << " " << params.width << "\n";
    std::cout << Commands::kSet << " " << Commands::kHeight << " " << params.height << "\n";
    for (size_t i = 0; i < params.enemy_ships_remains.size(); ++i) {
        std::cout << Commands::kSet << " " << Commands::kCount << " " 
            << i + 1 << " " << params.enemy_ships_remains[i] << "\n";
    }
}

void CMDHandler::PrintAmogus() {
    std::cout << "MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMXOdolllodkOKNMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMNx.              cxXMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMWo     ........       .xNMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMO.   ................     oNMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMx   .....................    dMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMd   ........................   ;WMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMk   ..........................   .NMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMO   .............................  ;WMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMW.  ..............................   :MMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMM:   ............                      OMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMM0   .........       .,:clloooooool:,    .xMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMM;   ........    :dkO0000000KXXXXKK00Oxc   ,NMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMO   ........   .;c00000000WMMMMMMMMMWNK0O:   NMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMM,   ........   ;;;k0000000WMMMMMMMMMMMMN00o  lMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMW   .........  ';;;l00000000XWMMMMMMMMMMWO0O.  0MMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMNX0l   .........  ';;;;k0000000000KXNWWWWNX0000o  cMMMMMMMMMMM\n\
MMMMMMMMMMMMWKkl'       ..........  ';;;;;k0000000000000000000000d  .MMMMMMMMMMM\n\
MMMMMMMMMMN'            ..........  .;;;;;:x000000000000000000Oxo,  .MMMMMMMMMMM\n\
MMMMMMMMMM'   .......   ..........   ;;;;;;;cdkkOOO0000OOkkdoc;;;,  .MMMMMMMMMMM\n\
MMMMMMMMMO   ........   ..........   .;;;;;;;;;;;;;;;;;;;;;;;;;;;'  ,MMMMMMMMMMM\n\
MMMMMMMMW.  ........    ...........   ';;;;;;;;;;;;;;;;;;;;;;;;;;.  kMMMMMMMMMMM\n\
MMMMMMMMk   ........   .............   .';;;;;;;;;;;;;;;;;;;;;;;.  lMMMMMMMMMMMM\n\
MMMMMMMM;  .........   ..............     ..',,,;;;;;;;;;;;;,'.   cWMMMMMMMMMMMM\n\
MMMMMMMM   .........   .................            ....         ,MMMMMMMMMMMMMM\n\
MMMMMMMN   .........   .....................                     :MMMMMMMMMMMMMM\n\
MMMMMMMO   .........   ........................................  lMMMMMMMMMMMMMM\n\
MMMMMMMk   .........   ........................................  oMMMMMMMMMMMMMM\n\
MMMMMMMd  ..........   ........................................  xMMMMMMMMMMMMMM\n\
MMMMMMMo  ..........   ........................................  kMMMMMMMMMMMMMM\n\
MMMMMMMl  ..........   .......................................   OMMMMMMMMMMMMMM\n\
MMMMMMMl  ..........   .......................................   XMMMMMMMMMMMMMM\n\
MMMMMMMo  .........    .......................................   WMMMMMMMMMMMMMM\n\
MMMMMMMx   .........   .......................................   MMMMMMMMMMMMMMM\n\
MMMMMMMk   .........   .......................................  .MMMMMMMMMMMMMMM\n\
MMMMMMMO   .........   .......................................  ,MMMMMMMMMMMMMMM\n\
MMMMMMMX   .........   ......................................   lMMMMMMMMMMMMMMM\n\
MMMMMMMM   .........   ......................................   xMMMMMMMMMMMMMMM\n\
MMMMMMMM.  .........   ......................................   OMMMMMMMMMMMMMMM\n\
MMMMMMMM:   ........   ......................................   NMMMMMMMMMMMMMMM\n\
MMMMMMMMx   ........   ......................................  .MMMMMMMMMMMMMMMM\n\
MMMMMMMMX   ........    ....................................   oMMMMMMMMMMMMMMMM\n\
MMMMMMMMMc   .......    ....................................   OMMMMMMMMMMMMMMMM\n\
MMMMMMMMMW;             ...............               ......   0MMMMMMMMMMMMMMMM\n\
MMMMMMMMMMM0o.      .   ..............              ........   XMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMNNNWMM.  ..............   dkkOc   ...........   MMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMM,  ..............   WMMMO   ..........   cMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMo  ..............   MMMMN   ..........   OMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMO   .............  .MMMMM   ..........   WMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMN   .............  .MMMMM.  ..........  .MMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMM.  .............  ,MMMMM;  .........   cMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMM;   ...........   ,MMMMMo   ........   kMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMx                 ;MMMMMk             .WMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMW0xc.          ,oOXMMMMMXolllc:::clldOWMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMNXXXXXNWMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n\
MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n";
}
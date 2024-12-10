#include "RandomShooter.h"

#include <random>
#include <chrono>
#include <ctime>

#include "SparseEnemyField.h"

static BattleShip::Point GetRandPoint(const BattleShip::GameParams& game_params) {
    static std::mt19937_64 rnd(std::chrono::steady_clock::now().time_since_epoch().count());
    // static std::mt19937_64 rnd(13);
    return BattleShip::Point(rnd() % game_params.width, rnd() % game_params.width);
}

namespace BattleShip {

std::shared_ptr<EnemyField> RandomShooter::CreatePreferedField() const {
    return std::shared_ptr<EnemyField>(new SparseEnemyField);
}

Point RandomShooter::Shot(const std::shared_ptr<const EnemyField> enemy_field, const GameParams& params) {
    const int kMaxRandIter = 100;
    Point target;
    if (potential_ship_.HasPotentialCells()) {
        do {
            target = potential_ship_.PopPotentialCell();
        } while (enemy_field->GetCellType(target) != CellType::kUnknown);
    } else {
        int rand_iter = 0;
        do {
            target = GetRandPoint(params); 
            ++rand_iter;
        } while (enemy_field->GetCellType(target) != CellType::kUnknown && rand_iter < kMaxRandIter);
    }
    return last_shot_ = target;
}

void RandomShooter::SetShotResult(ShotResult shot_result, const GameParams& params) {
    switch (shot_result)
    {
    case ShotResult::kHit:
        potential_ship_.AddCell(last_shot_, params);
        break;
    case ShotResult::kKilled:
        potential_ship_.Clear();
        break;
    default:
        break;
    }
    // potential_ship_.Print();
}

void RandomShooter::Clear() {
    potential_ship_.Clear();
}

}
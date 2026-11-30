#pragma once

#include <array>
#include <string>
#include <vector>

namespace turnforge {

constexpr int GridSize = 8;
constexpr int PlayerMaxHp = 12;
constexpr int EnemyMaxHp = 6;

struct Position {
    int x = 0;
    int y = 0;
};
bool operator==(Position a, Position b);
bool operator!=(Position a, Position b);
bool inBounds(Position p);
int distance(Position a, Position b);

enum class Phase { Title, PlayerTurn, EnemyTurn, Won, Lost };

struct Unit {
    Position position;
    int hp = 0;
    bool alive() const { return hp > 0; }
};

struct EnemyIntent {
    int enemy = -1;
    std::vector<Position> route;
    int damage = 0;
};

struct Game {
    int arena = 0;
    std::array<bool, GridSize * GridSize> walls{};
    Unit player{{1, 6}, PlayerMaxHp};
    std::array<Unit, 2> enemies{{{{6, 1}, EnemyMaxHp}, {{6, 5}, EnemyMaxHp}}};
    Phase phase = Phase::Title;
    int round = 1;
    bool moved = false;
    bool attacked = false;
    bool guarding = false;
    Position moveOrigin{1, 6};
    int enemyIndex = 0;
    int lastAttacker = -1;
    std::string pendingMoveLog;
    std::vector<std::string> log;
    std::string message;

    Game();
    void setArena(int index);
    void start();
    void toTitle();
    bool wallAt(Position p) const;
    bool occupied(Position p) const;
    int enemyAt(Position p) const;
    bool canMove() const;
    bool canUndoMove() const;
    bool canAttack(int enemy) const;
    bool canGuard() const;
    std::vector<Position> path(Position from, Position to) const;
    std::array<int, GridSize * GridSize> movementDistances() const;
    bool tryMove(Position to);
    bool tryUndoMove();
    bool tryAttack(int enemy);
    bool tryGuard();
    bool endTurn();
    int activeEnemy() const;
    void stepEnemy();
    std::vector<EnemyIntent> enemyIntents() const;
    std::vector<EnemyIntent> previewAt(Position to) const;
    bool validInitialLayout() const;

private:
    void reset();
    void note(const std::string& text);
    bool reject(const std::string& text);
    void finishEnemyTurn();
};

} // namespace turnforge

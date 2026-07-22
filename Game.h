#pragma once

#include "Enemy.h"
#include "Player.h"

#include <memory>

class Game {
private:
    std::unique_ptr<Player> player;
    int wave;
    bool running;

    Player::Role chooseRole();
    void showMenu();
    void playerTurn(std::unique_ptr<Enemy>& enemy);
    void enemyTurn(std::unique_ptr<Enemy>& enemy);
    void battle(std::unique_ptr<Enemy> enemy);
    void pause();

public:
    Game();
    void run();
};

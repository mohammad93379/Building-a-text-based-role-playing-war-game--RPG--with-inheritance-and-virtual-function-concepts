#include "Game.h"

#include <iostream>
#include <limits>

Game::Game() : wave(0), running(true) {}

Player::Role Game::chooseRole() {
    std::cout << "\n=== انتخاب نقش ===\n";
    std::cout << "1. فرمانده  (HP بالا، دفاع خوب، حمله هماهنگ)\n";
    std::cout << "2. تک‌تیرانداز (آسیب بالا، شلیک دقیق)\n";
    std::cout << "3. پزشک      (درمان خود، آسیب کمتر)\n";
    std::cout << "انتخاب: ";

    int choice = 0;
    std::cin >> choice;

    switch (choice) {
        case 1: return Player::Role::Commander;
        case 2: return Player::Role::Sniper;
        case 3: return Player::Role::Medic;
        default:
            std::cout << "انتخاب نامعتبر. فرمانده انتخاب شد.\n";
            return Player::Role::Commander;
    }
}

void Game::showMenu() {
    std::cout << "\n--- منوی نبرد ---\n";
    std::cout << "1. حمله\n";
    std::cout << "2. توانایی ویژه\n";
    std::cout << "3. نمایش وضعیت\n";
    std::cout << "4. فرار (بازی تمام می‌شود)\n";
    std::cout << "انتخاب: ";
}

void Game::playerTurn(std::unique_ptr<Enemy>& enemy) {
    showMenu();

    int choice = 0;
    std::cin >> choice;

    switch (choice) {
        case 1:
            player->attack(*enemy);
            break;
        case 2:
            player->useSpecial(*enemy);
            break;
        case 3:
            std::cout << "\n--- وضعیت نیروها ---\n";
            player->displayInfo();
            enemy->displayInfo();
            playerTurn(enemy);
            return;
        case 4:
            std::cout << "\n>>> از میدان جنگ فرار کردید. بازی پایان یافت.\n";
            running = false;
            return;
        default:
            std::cout << "انتخاب نامعتبر!\n";
            playerTurn(enemy);
            return;
    }
}

void Game::enemyTurn(std::unique_ptr<Enemy>& enemy) {
    if (enemy->isAlive()) {
        enemy->attack(*player);
    }
}

void Game::battle(std::unique_ptr<Enemy> enemy) {
    std::cout << "\n========================================\n";
    std::cout << "       موج " << wave << " - نبرد آغاز شد!\n";
    std::cout << "========================================\n\n";

    enemy->displayInfo();
    player->displayInfo();

    while (player->isAlive() && enemy->isAlive() && running) {
        playerTurn(enemy);
        if (!running || !player->isAlive() || !enemy->isAlive()) {
            break;
        }
        enemyTurn(enemy);
        std::cout << "\n";
    }

    if (player->isAlive() && !enemy->isAlive()) {
        std::cout << "\n*** " << enemy->getName() << " شکست خورد! ***\n";
        player->gainExperience(30 + wave * 10);
    } else if (!player->isAlive()) {
        std::cout << "\n>>> شما در میدان جنگ سقوط کردید...\n";
        running = false;
    }
}

void Game::pause() {
    std::cout << "\n[Enter برای ادامه]";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Game::run() {
    std::cout << "╔══════════════════════════════════════╗\n";
    std::cout << "║   جنگ متن‌محور - RPG نظامی          ║\n";
    std::cout << "║   (ارث‌بری + توابع مجازی)           ║\n";
    std::cout << "╚══════════════════════════════════════╝\n";

    player = std::make_unique<Player>(chooseRole());
    std::cout << "\n>>> " << player->getName() << " آماده نبرد است!\n";
    pause();

    while (running && wave < 5) {
        ++wave;
        battle(createRandomEnemy(wave));
        if (running && player->isAlive()) {
            pause();
        }
    }

    if (player->isAlive() && running) {
        std::cout << "\n╔══════════════════════════════════════╗\n";
        std::cout << "║         پیروزی! همه موج‌ها تمام شد   ║\n";
        std::cout << "║   سطح نهایی: " << player->getLevel() << "                        ║\n";
        std::cout << "╚══════════════════════════════════════╝\n";
    }

    std::cout << "\nممنون از بازی!\n";
}

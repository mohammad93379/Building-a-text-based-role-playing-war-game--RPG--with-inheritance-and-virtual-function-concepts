#include "Enemy.h"

#include <cstdlib>
#include <iostream>

Enemy::Enemy(std::string n, int hp, int atk, int def)
    : Unit(std::move(n), hp, atk, def) {}

void Enemy::attack(Unit& target) {
    int damage = calcDamage();
    std::cout << "<<< " << name << " (" << getType() << ") به "
              << target.getName() << " حمله می‌کند! آسیب: " << damage << "\n";
    target.takeDamage(damage);
}

void Enemy::displayInfo() const {
    std::cout << "  [دشمن] ";
    Unit::displayInfo();
}

Infantry::Infantry() : Enemy("سرباز دشمن", 60, 14, 3) {}

void Infantry::attack(Unit& target) {
    std::cout << "<<< " << name << " با رگبار مسلسل حمله می‌کند!\n";
    Enemy::attack(target);
}

std::string Infantry::getType() const {
    return "پیاده‌نظام";
}

ArmoredUnit::ArmoredUnit() : Enemy("تانک دشمن", 100, 16, 12) {}

void ArmoredUnit::attack(Unit& target) {
    std::cout << "<<< " << name << " با گلوله زره‌شکن شلیک می‌کند!\n";
    Enemy::attack(target);
}

std::string ArmoredUnit::getType() const {
    return "واحد زرهی";
}

Artillery::Artillery() : Enemy("توپخانه دشمن", 70, 22, 5) {}

void Artillery::attack(Unit& target) {
    std::cout << "<<< " << name << " یک بمباران سنگین انجام می‌دهد!\n";
    Enemy::attack(target);
}

std::string Artillery::getType() const {
    return "توپخانه";
}

int Artillery::calcDamage() const {
    return attackPower + 5;
}

std::unique_ptr<Enemy> createRandomEnemy(int wave) {
    int roll = std::rand() % 3;
    std::unique_ptr<Enemy> enemy;

    switch (roll) {
        case 0: enemy = std::make_unique<Infantry>(); break;
        case 1: enemy = std::make_unique<ArmoredUnit>(); break;
        default: enemy = std::make_unique<Artillery>(); break;
    }

    if (wave > 1) {
        enemy->boostStats((wave - 1) * 10, (wave - 1) * 3);
    }
    return enemy;
}

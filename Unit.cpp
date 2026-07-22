#include "Unit.h"

#include <iostream>

Unit::Unit(std::string n, int hp, int atk, int def)
    : name(std::move(n)), health(hp), maxHealth(hp), attackPower(atk), defense(def) {}

void Unit::displayInfo() const {
    std::cout << name << " [" << getType() << "] "
              << "HP: " << health << "/" << maxHealth
              << " | ATK: " << attackPower
              << " | DEF: " << defense << "\n";
}

int Unit::calcDamage() const {
    return attackPower;
}

void Unit::takeDamage(int damage) {
    int actual = damage - defense;
    if (actual < 1) {
        actual = 1;
    }
    health -= actual;
    if (health < 0) {
        health = 0;
    }
}

void Unit::boostStats(int extraHp, int extraAtk) {
    maxHealth += extraHp;
    health += extraHp;
    attackPower += extraAtk;
}

bool Unit::isAlive() const {
    return health > 0;
}

int Unit::getHealth() const {
    return health;
}

int Unit::getMaxHealth() const {
    return maxHealth;
}

const std::string& Unit::getName() const {
    return name;
}

#include "Player.h"

#include <iostream>

Player::Player(Role r) : Unit("", 0, 0, 0), level(1), experience(0), specialCooldown(0), role(r) {
    switch (role) {
        case Role::Commander:
            name = "فرمانده";
            maxHealth = health = 120;
            attackPower = 18;
            defense = 8;
            break;
        case Role::Sniper:
            name = "تک‌تیرانداز";
            maxHealth = health = 80;
            attackPower = 28;
            defense = 4;
            break;
        case Role::Medic:
            name = "پزشک";
            maxHealth = health = 100;
            attackPower = 12;
            defense = 6;
            break;
    }
}

void Player::attack(Unit& target) {
    int damage = calcDamage();
    std::cout << ">>> " << name << " به " << target.getName()
              << " حمله می‌کند و " << damage << " آسیب وارد می‌کند!\n";
    target.takeDamage(damage);
    if (specialCooldown > 0) {
        --specialCooldown;
    }
}

void Player::displayInfo() const {
    std::cout << name << " [" << roleName() << " - سطح " << level << "] "
              << "HP: " << health << "/" << maxHealth
              << " | ATK: " << attackPower
              << " | DEF: " << defense
              << " | XP: " << experience << "\n";
}

std::string Player::getType() const {
    return roleName();
}

int Player::calcDamage() const {
    return attackPower + (level - 1) * 2;
}

void Player::useSpecial(Unit& target) {
    if (!canUseSpecial()) {
        std::cout << ">>> توانایی ویژه هنوز آماده نیست!\n";
        return;
    }

    specialCooldown = 3;

    switch (role) {
        case Role::Commander:
            std::cout << ">>> " << name << " دستور «حمله هماهنگ» صادر می‌کند!\n";
            target.takeDamage(calcDamage() + 15);
            break;
        case Role::Sniper:
            std::cout << ">>> " << name << " شلیک دقیق انجام می‌دهد!\n";
            target.takeDamage(calcDamage() * 2);
            break;
        case Role::Medic:
            std::cout << ">>> " << name << " خود را در میدان درمان می‌کند!\n";
            health += 30;
            if (health > maxHealth) {
                health = maxHealth;
            }
            break;
    }
}

bool Player::canUseSpecial() const {
    return specialCooldown == 0;
}

void Player::gainExperience(int amount) {
    experience += amount;
    std::cout << ">>> +" << amount << " تجربه دریافت شد.\n";
    while (experience >= level * 50) {
        experience -= level * 50;
        levelUp();
    }
}

int Player::getLevel() const {
    return level;
}

std::string Player::roleName() const {
    switch (role) {
        case Role::Commander: return "فرمانده";
        case Role::Sniper:    return "تک‌تیرانداز";
        case Role::Medic:     return "پزشک";
    }
    return "ناشناخته";
}

void Player::levelUp() {
    ++level;
    maxHealth += 15;
    health = maxHealth;
    attackPower += 4;
    defense += 2;
    std::cout << "\n*** ارتقای سطح! اکنون سطح " << level << " هستید. ***\n\n";
}

#pragma once

#include "Unit.h"

#include <memory>
#include <vector>

// دشمن پایه
class Enemy : public Unit {
public:
    Enemy(std::string n, int hp, int atk, int def);

    void attack(Unit& target) override;
    void displayInfo() const override;
};

// پیاده‌نظام - سریع ولی ضعیف
class Infantry : public Enemy {
public:
    Infantry();

    void attack(Unit& target) override;
    std::string getType() const override;
};

// واحد زرهی - دفاع بالا
class ArmoredUnit : public Enemy {
public:
    ArmoredUnit();

    void attack(Unit& target) override;
    std::string getType() const override;
};

// توپخانه - آسیب سنگین
class Artillery : public Enemy {
public:
    Artillery();

    void attack(Unit& target) override;
    std::string getType() const override;
    int calcDamage() const override;
};

// ساخت دشمن تصادفی برای هر موج
std::unique_ptr<Enemy> createRandomEnemy(int wave);

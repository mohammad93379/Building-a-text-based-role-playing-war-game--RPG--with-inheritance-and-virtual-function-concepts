#pragma once

#include <string>

// کلاس پایه برای همه واحدهای جنگی
class Unit {
protected:
    std::string name;
    int health;
    int maxHealth;
    int attackPower;
    int defense;

public:
    Unit(std::string n, int hp, int atk, int def);
    virtual ~Unit() = default;

    virtual void attack(Unit& target) = 0;
    virtual void displayInfo() const;
    virtual std::string getType() const = 0;
    virtual int calcDamage() const;

    void takeDamage(int damage);
    void boostStats(int extraHp, int extraAtk);
    bool isAlive() const;
    int getHealth() const;
    int getMaxHealth() const;
    const std::string& getName() const;
};

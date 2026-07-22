#pragma once

#include "Unit.h"

// بازیکن با توانایی‌های مخصوص هر نقش
class Player : public Unit {
private:
    int level;
    int experience;
    int specialCooldown;

public:
    enum class Role { Commander, Sniper, Medic };

    Player(Role role);

    void attack(Unit& target) override;
    void displayInfo() const override;
    std::string getType() const override;
    int calcDamage() const override;

    void useSpecial(Unit& target);
    bool canUseSpecial() const;
    void gainExperience(int amount);
    int getLevel() const;

private:
    Role role;
    std::string roleName() const;
    void levelUp();
};

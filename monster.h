#pragma once

class Monster
{
public:
    Monster(int type, float x, float y);
//    ~Monster();

    virtual void think() = 0;

    int type;
    int frame;
    float x, y;

private:
};

class MonsterKnight : public Monster
{
    void think() override;
};

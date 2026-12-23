#pragma once

class Projectile
{
public:
    Projectile(int type, float x, float y, float dx, float dy);

    void update();

    int type;
    float x, y;
    float dx, dy;

private:
};

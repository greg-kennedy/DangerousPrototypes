#include "projectile.h"

Projectile::Projectile(int type, float x, float y, float dx, float dy) : type(type), x(x), y(y), dx(dx), dy(dy) {}

void Projectile::update() {
	x += dx;
	y += dy;
}

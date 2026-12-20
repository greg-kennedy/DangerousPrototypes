#include "monster.h"

Monster::Monster(int type, float x, float y) : type(type), x(x), y(y), frame(0) {}

void MonsterKnight::think() {
	x += 0.1;
}

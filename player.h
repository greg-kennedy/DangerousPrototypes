#pragma once

class Player {
public:
	Player();

	// gfx
	bool flip;
	int frame;

	// position
	float x;
	float y;
	//
	float vx;
	float vy;

	int cooldown;

	int ammo;
};

#pragma once
#include "../raylib/raylib.h"


struct sPosDeg {
	Vector2 pos{ 0 };
	float angle{ 0.f };
	float vel{ 0.f };
};

class Trilito
{
public:
	Trilito(Color color, sPosDeg ext);

	void update(float dtime);
	void render();

	void changeAngle(float newang);

	Vector2 getPosition()		{ return mExtrin.pos; }
	float getAngle()				{ return mExtrin.angle; }

private:
	Vector2 rotateVec(const Vector2 &ve, float rad);

private:
	Color mColor;

	sPosDeg mExtrin;

	Vector2 v1;
	Vector2 v2;
	Vector2 v3;

	Vector2 dir;

	bool isCambio;
	float newAng;
	float dsgn;

	float acctm;
};


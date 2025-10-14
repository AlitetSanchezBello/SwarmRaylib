#pragma once
#include "../graphics/Trilito.h"
#include <vector>

constexpr float ReachGap = 30.f;
constexpr float Speed = 10.f;

class Trilmgr
{
public:
	Trilmgr(int cuantos, Vector2 dims);

	void update(float dtime);
	void render();

private:
	Vector2 mDims;
	std::vector<Trilito> mTriangs;
};


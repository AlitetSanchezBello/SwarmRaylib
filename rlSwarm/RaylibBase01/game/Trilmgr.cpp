#include "Trilmgr.h"
#include <random>
#include <utility>

std::pair<int, int> getRandomWithGap(Vector2 dims, int gap) 
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> disX(gap, (int)dims.x - gap);
	std::uniform_int_distribution<> disY(gap, (int)dims.y - gap);

	return std::make_pair(disX(gen), disY(gen));
}

float getRandomAngle360()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<> disf(0.f, 359.f);

	return static_cast<float>(disf(gen));
}

Trilmgr::Trilmgr(int cuantos, Vector2 dims)
	: mDims{ dims }
{
	for (size_t i = 0; i < cuantos; i++) {
		auto [rnx, rny] = getRandomWithGap(dims, 75);
		float ann = getRandomAngle360();

		sPosDeg sp{ {rnx,rny}, ann, Speed };
		mTriangs.emplace_back(LIME, sp);
	}
}

void Trilmgr::update(float dtime)
{
	for (auto &tri : mTriangs) {
		Vector2 pos = tri.getPosition();
		if (pos.x < ReachGap || pos.x > mDims.x - ReachGap) {
			float angle = tri.getAngle();
			tri.changeAngle(angle + 180.f);
		}
		if (pos.y < ReachGap || pos.y > mDims.y - ReachGap) {
			float angle = tri.getAngle();
			tri.changeAngle(angle + 180.f);
		}
		tri.update(dtime);
	}
}

void Trilmgr::render()
{
	for (auto tri : mTriangs) {
		tri.render();
	}
}

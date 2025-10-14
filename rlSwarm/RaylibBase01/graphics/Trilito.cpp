#include "Trilito.h"
#include <cmath>

Trilito::Trilito(Color color, sPosDeg ext)
	: mExtrin{ ext }, mColor(color)
	, isCambio(false), newAng(ext.angle)
	, dsgn(1.f), acctm(0.f)
{
	float rad = DEG2RAD * ext.angle;
	
	v1 = Vector2{ 7.f, 10.f };
  v2 = Vector2{ 0.f, -10.f };
  v3 = Vector2{ -7.f, 10.f };

	dir = Vector2{ sinf(rad), -cosf(rad) };
}

void Trilito::update(float dtime)
{
	if (isCambio) {
		mExtrin.angle += dsgn * dtime * mExtrin.vel * 8.f;

		if(fabs(newAng - mExtrin.angle) < 2.f) {
			mExtrin.angle = newAng;
			//isCambio = false;
		}
		float rad = DEG2RAD * mExtrin.angle;
		dir = Vector2{ sinf(rad), -cosf(rad) };

		acctm += dtime;
		if (acctm > 10.f) {
			isCambio = false;
		}
	}
	float dmov = mExtrin.vel * dtime;
	mExtrin.pos.x += dmov * dir.x;
	mExtrin.pos.y += dmov * dir.y;
}

void Trilito::render()
{
	float rad = DEG2RAD * mExtrin.angle;
	Vector2 tvec[3];
	tvec[0] = rotateVec(v1, rad);
	tvec[1] = rotateVec(v2, rad);
	tvec[2] = rotateVec(v3, rad);
	for (auto& vv : tvec) {
		vv.x += mExtrin.pos.x, vv.y += mExtrin.pos.y;
	}
	
	DrawTriangle(tvec[0], tvec[1], tvec[2], mColor);
}

void Trilito::changeAngle(float newang)
{
	if (isCambio) {	return; }

	if (newang > 360.f)		{ newang -= 360.f; }
	if (newang < -360.f)	{ newang += 360.f; }
	if (newang < 0.f) { newang += 360.f; }
	newAng = newang;
	dsgn = newang > mExtrin.angle ? 1.f : -1.f;
	isCambio = true;
}

Vector2 Trilito::rotateVec(const Vector2& ve, float rad)
{
	float x1 = (ve.x * cosf(rad)) - (ve.y * sinf(rad));
	float y1 = (ve.x * sinf(rad)) + (ve.y * cosf(rad));
	return { x1,y1 };
}

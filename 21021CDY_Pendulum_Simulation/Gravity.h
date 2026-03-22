#pragma once

#include "Vector2.h"

class Gravity
{
private:
	float g_Acceleration;
public:
	Gravity();

	float GetG();
	void SetG(float a);
};


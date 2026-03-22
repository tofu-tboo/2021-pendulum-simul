#pragma once

#include "Pendulum.h"

class Scene
{
private:
	HBITMAP pendulumImage;
public:
	Scene();

	void ShowObject(HDC& hdc, HINSTANCE hInst, const Pendulum* obj);
	void LoadBitMap(HINSTANCE hInst);


};


#pragma once

#include "Gravity.h"
#include "Scene.h"
#include "Pendulum.h"
#include "CInput.h"
#include "Rope.h"

class WindowSystem : public Singleton<WindowSystem>
{
private:
	HINSTANCE _hInstance;
	HWND _hWnd;

	WCHAR _szTitle[MAX_LOADSTRING];
	WCHAR _szWindowClass[MAX_LOADSTRING];

private:
	Gravity* _gravity;
	CInput* _input;
	Scene* _scene;
	Pendulum* _pendulum;
	Rope* _rope;

	bool _objectAllInitialized;
	bool _stop;

	HWND _ckBxShowF;//합력 보기
	HWND _ckBxShowV;//속도 보기
	HWND _ckBxShowFu;//원심력 보기
	HWND _ckBxShowPe;//구심력 보기
	HWND _ckBxShowGravity;//중력 보기
	HWND _ckBxShowTension;//장력 보기
	HWND _ckBxStop;//멈춤
	
	HWND _scrArmLength;//줄 길이 정하기
	HWND _edArmLength;//줄 길이 표시

	HWND _scrTheta;//각 정하기
	HWND _edTheta;//각 표시

	HWND _scrMass;//질량 정하기
	HWND _edMass;//질량 표시
	
	HWND _scrGravity;//중력 정하기
	HWND _edGravity;//중력 표시
public:
	WindowSystem();
	~WindowSystem();

	bool Initialize(HINSTANCE hInstance);
	int Run();

	LRESULT AppProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	void FrameTimer(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

private:
	void Shutdown();
	void Release();

	void ClassLoadString(HINSTANCE hInstance);
	void MyResisterClass(HINSTANCE hInstance);
	bool CreateSystemWindow(int sW, int sH);

	void InitializeControl(HWND hWnd);
};


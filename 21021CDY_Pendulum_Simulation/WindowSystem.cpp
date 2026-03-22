#include "framework.h"
#include "Resource.h"

#include "WindowSystem.h"

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	return WindowSystem::Instance()->AppProc(hWnd, message, wParam, lParam);
}


WindowSystem::WindowSystem()
{
	_hInstance = NULL;
	_hWnd = NULL;

	memset(_szTitle, 0, MAX_LOADSTRING);
	memset(_szWindowClass, 0, MAX_LOADSTRING);

	_gravity = NULL;
	_pendulum = NULL;
	_scene = NULL;
	_input = NULL;

	_objectAllInitialized = false;
	_stop = false;

}

WindowSystem::~WindowSystem()
{
}

bool WindowSystem::Initialize(HINSTANCE hInstance)
{
	_hInstance = hInstance;


	ClassLoadString(hInstance);

	MyResisterClass(hInstance);

	if (!CreateSystemWindow(SCREEN_WIDTH, SCREEN_HEIGHT))
	{
		MessageBox(NULL, L"윈도우 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}

	_gravity = new Gravity;
	if (!_gravity)
	{
		MessageBox(NULL, L"중력장 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}

	_rope = new Rope(300);
	if (!_rope)
	{
		MessageBox(NULL, L"줄 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}

	_pendulum = new Pendulum(PI / 4, _rope);
	if (!_pendulum)
	{
		MessageBox(NULL, L"추 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}


	_input = new CInput;
	if (!_input)
	{
		MessageBox(NULL, L"입력 기능 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}

	_scene = new Scene;
	if (!_scene)
	{
		MessageBox(NULL, L"씬 생성에 실패했습니다.", L"오류", MB_OK);
		return false;
	}
	_scene->LoadBitMap(hInstance);


	_objectAllInitialized = true;
	return true;
}

int WindowSystem::Run()
{
	MSG msg;
	while (true)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
				break;
			else if (_input->IsKeyDowned(VK_ESCAPE))
				Shutdown();


			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	Shutdown();

	return (int)msg.wParam;
}
void WindowSystem::FrameTimer(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (wParam)//타이머는 wParam에 들어옴
	{
		case SIMULATION_FRAME_TIMER:
		{
			RECT area;
			area.left = 0;
			area.right = SCREEN_WIDTH;
			area.top = 0;
			area.bottom = SCREEN_HEIGHT / 20 * 18 - 40;
			if(!_input->IsKeyDowned(VK_SPACE))
				InvalidateRect(hWnd, &area, TRUE);
			break;

			break;
		}
	}
}
LRESULT WindowSystem::AppProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	static int n = 0;
	
	switch (message)
	{
		case WM_CREATE:
			SetTimer(hWnd, SIMULATION_FRAME_TIMER, FRAME_MS, NULL);

			InitializeControl(hWnd);

			break;
		case WM_SIZE://화면 크기 수정 불가
			if (_objectAllInitialized)
			{
				RECT curArea;
				GetWindowRect(hWnd, &curArea);
				MoveWindow(hWnd, curArea.left, curArea.top, SCREEN_WIDTH, SCREEN_HEIGHT, FALSE);
			}
			break;
		case WM_TIMER:
			FrameTimer(hWnd, message, wParam, lParam);
			break;
		case WM_DESTROY:
			PostQuitMessage(0);//WM_QUIT 메세지 발생 -> Run에서 받음

			break;
		case WM_CLOSE:
			PostQuitMessage(0);//WM_QUIT 메세지 발생 -> Run에서 받음

			break;
		case WM_HSCROLL:
		{
			int pos = 0;
			int wmId = LOWORD(wParam);

			int scrollID = NULL;

			if ((HWND)lParam == _scrArmLength)//HWND는 lPara에 들어옴
			{
				pos = GetScrollPos(_scrArmLength, SB_CTL);
				scrollID = SCROLLBAR_ARML;
			}
			else if ((HWND)lParam == _scrTheta)
			{
				pos = GetScrollPos(_scrTheta, SB_CTL);
				scrollID = SCROLLBAR_THETA;
			}
			else if ((HWND)lParam == _scrMass)
			{
				pos = GetScrollPos(_scrMass, SB_CTL);
				scrollID = SCROLLBAR_MASS;
			}
			else if ((HWND)lParam == _scrGravity)
			{
				pos = GetScrollPos(_scrGravity, SB_CTL);
				scrollID = SCROLLBAR_GRAVITY;
			}
			switch (scrollID)
			{
				case SCROLLBAR_ARML:
					switch (wmId)
					{
					case SB_LINELEFT://맨끝 버튼
						pos = max(ROPE_LENGTH_MIN, pos - 1);
						break;
					case SB_LINERIGHT:
						pos = min(ROPE_LENGTH_MAX, pos + 1);
						break;
					case SB_PAGELEFT://그 사이 공간
						pos = max(ROPE_LENGTH_MIN, pos - 10);
						break;
					case SB_PAGERIGHT:
						pos = min(ROPE_LENGTH_MAX, pos + 10);
						break;
					case SB_THUMBTRACK:
						pos = HIWORD(wParam);
						break;
					}
					break;
				case SCROLLBAR_THETA:
					switch (wmId)
					{
					case SB_LINELEFT://맨끝 버튼
						pos = max(0, pos - 1);
						break;
					case SB_LINERIGHT:
						pos = min(ANGLE_MAX * 2, pos + 1);
						break;
					case SB_PAGELEFT://그 사이 공간
						pos = max(0, pos - 10);
						break;
					case SB_PAGERIGHT:
						pos = min(ANGLE_MAX * 2, pos + 10);
						break;
					case SB_THUMBTRACK:
						pos = HIWORD(wParam);
						break;
					}
					break;
				case SCROLLBAR_MASS:
					switch (wmId)
					{
					case SB_LINELEFT://맨끝 버튼
						pos = max(MASS_MIN, pos - 1);
						break;
					case SB_LINERIGHT:
						pos = min(MASS_MAX * 2, pos + 1);
						break;
					case SB_PAGELEFT://그 사이 공간
						pos = max(MASS_MIN, pos - 10);
						break;
					case SB_PAGERIGHT:
						pos = min(MASS_MAX * 2, pos + 10);
						break;
					case SB_THUMBTRACK:
						pos = HIWORD(wParam);
						break;
					}
					break;
				case SCROLLBAR_GRAVITY:
					switch (wmId)
					{
					case SB_LINELEFT://맨끝 버튼
						pos = max(GRAVITY_MIN, pos - 1);
						break;
					case SB_LINERIGHT:
						pos = min(GRAVITY_MAX * 2, pos + 1);
						break;
					case SB_PAGELEFT://그 사이 공간
						pos = max(GRAVITY_MIN, pos - 10);
						break;
					case SB_PAGERIGHT:
						pos = min(GRAVITY_MAX * 2, pos + 10);
						break;
					case SB_THUMBTRACK:
						pos = HIWORD(wParam);
						break;
					}
					break;
			}
			SetScrollPos((HWND)lParam, SB_CTL, pos, TRUE);

			switch (scrollID)
			{
				case SCROLLBAR_ARML:
				{	
					_rope->SetLength(pos);
					_pendulum->SetThisAngle();

					TCHAR* l = new TCHAR[5];
					memset(l, 0, 5);
					swprintf(l, L"%d", (int)(_rope->GetLength()));
					TCHAR* an = new TCHAR[3];
					memset(an, 0, 3);
					int angle = (int)(_pendulum->GetAngle() * 180 / PI);
					swprintf(an, L"%d", angle);
					SetWindowText(_edArmLength, l);
					SetWindowText(_edTheta, an);
					SetScrollPos(_scrTheta, SB_CTL, angle + 90, TRUE);

					break;
				}
				case SCROLLBAR_THETA:
				{
					_pendulum->SetAngle((pos - 90) * PI / 180);

					TCHAR* an = new TCHAR[3];
					memset(an, 0, 3);
					swprintf(an, L"%d", (int)(_pendulum->GetAngle() * 180 / PI));
					SetWindowText(_edTheta, an);
					break;
				}
				case SCROLLBAR_MASS:
				{
					_pendulum->SetMass((float)pos / 100);

					TCHAR* m = new TCHAR[10];
					memset(m, 0, 10);
					swprintf(m, L"%.2f", _pendulum->GetMass());
					SetWindowText(_edMass, m);
					break;
				}
				case SCROLLBAR_GRAVITY:
				{
					_gravity->SetG((float)pos / 10);

					TCHAR* g = new TCHAR[10];
					memset(g, 0, 10);
					swprintf(g, L"%.2f", _gravity->GetG());
					SetWindowText(_edGravity, g);
					break;
				}
			}
			break;
		}

		case WM_COMMAND:
			{
				int wmId = LOWORD(wParam);
				switch (wmId)
				{
				case CHECKBOX_F:
					if (SendMessage(_ckBxShowF, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxShowF, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxShowF, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				case CHECKBOX_V:
					if (SendMessage(_ckBxShowV, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxShowV, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxShowV, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				case CHECKBOX_FU:
					if (SendMessage(_ckBxShowFu, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxShowFu, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxShowFu, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				case CHECKBOX_PE:
					if (SendMessage(_ckBxShowPe, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxShowPe, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxShowPe, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				case CHECKBOX_GRAVITY:
					if (SendMessage(_ckBxShowGravity, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxShowGravity, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxShowGravity, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				case CHECKBOX_TENSION:
					if (SendMessage(_ckBxShowTension, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxShowTension, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxShowTension, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				case CHECKBOX_STOP:
					if (SendMessage(_ckBxStop, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						SendMessage(_ckBxStop, BM_SETCHECK, BST_CHECKED, 0);

					}
					else
					{
						SendMessage(_ckBxStop, BM_SETCHECK, BST_UNCHECKED, 0);

					}
					break;
				}
			}
		break;
		case WM_PAINT:
			{
				
				PAINTSTRUCT ps;
				HDC hdc = BeginPaint(hWnd, &ps);

				TCHAR* A = new TCHAR[50];
				TCHAR* V = new TCHAR[50];
				TCHAR* AN = new TCHAR[50];

				memset(A, 0, 50);
				memset(V, 0, 50);
				memset(AN, 0, 50);

				TextOut(hdc, SCREEN_WIDTH / 100 + 315, SCREEN_HEIGHT / 20 * 18 - 40, L"Rope Length & Angle", 19);
				TextOut(hdc, SCREEN_WIDTH / 100 + 525, SCREEN_HEIGHT / 20 * 18 - 40, L"Mass & Gravity", 14);

				if (_objectAllInitialized)
				{

					
					float g = _gravity->GetG();

					float coefFu = g * sin(_pendulum->GetAngle()) / _rope->GetLength();
					float coefPe = 2 * g * (cos(_pendulum->GetAngle())- cos(_pendulum->GetMaxAngle())) / _rope->GetLength();
					float gapX = _pendulum->GetPos().x;
					float gapY = _pendulum->GetPos().y;
					Vector2<float> a(-coefFu * gapY - coefPe * gapX, coefFu * gapX - coefPe * gapY);
					
					if (SendMessage(_ckBxStop, BM_GETCHECK, 0, 0) == BST_UNCHECKED)
					{
						_pendulum->SetAcceleration(a);
						_pendulum->AddVelocity(_pendulum->nGetAcceleration());
						_pendulum->Translate(_pendulum->nGetVelocity());
					}

					_scene->ShowObject(hdc, _hInstance, _pendulum);

					HPEN newPen, oldPen;
					oldPen = (HPEN)GetCurrentObject(hdc, OBJ_PEN);
					newPen = NULL;
					Vector2<float> uvPos = _pendulum->GetPosUV();


					
					
					
					if (SendMessage(_ckBxShowF, BM_GETCHECK, 0, 0) == BST_CHECKED)
					{
						a *= _pendulum->GetMass();
						newPen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
						SelectObject(hdc, (HGDIOBJ)newPen);
						MoveToEx(hdc, uvPos.x, uvPos.y, nullptr);
						LineTo(hdc, uvPos.x + a.x, uvPos.y + a.y);
						Ellipse(hdc, uvPos.x + a.x - 4, uvPos.y + a.y - 4, uvPos.x + a.x + 4, uvPos.y + a.y + 4);
					}
					if (SendMessage(_ckBxShowFu, BM_GETCHECK, 0, 0) == BST_CHECKED)
					{
						Vector2<float> centFu(-coefFu * gapY, coefFu * gapX);//원심력
						centFu *= _pendulum->GetMass();

						newPen = CreatePen(PS_SOLID, 3, RGB(0, 0, 255));
						SelectObject(hdc, (HGDIOBJ)newPen);
						MoveToEx(hdc, uvPos.x, uvPos.y, nullptr);
						LineTo(hdc, uvPos.x + centFu.x, uvPos.y + centFu.y);
						Ellipse(hdc, uvPos.x + centFu.x - 4, uvPos.y + centFu.y - 4, uvPos.x + centFu.x + 4, uvPos.y + centFu.y + 4);
					}
					if (SendMessage(_ckBxShowPe, BM_GETCHECK, 0, 0) == BST_CHECKED)
					{
						Vector2<float> centPe(-coefPe * gapX, -coefPe * gapY);//구심력
						centPe *= _pendulum->GetMass();
						newPen = CreatePen(PS_SOLID, 3, RGB(0, 255, 0));
						SelectObject(hdc, (HGDIOBJ)newPen);
						MoveToEx(hdc, uvPos.x, uvPos.y, nullptr);
						LineTo(hdc, uvPos.x + centPe.x, uvPos.y + centPe.y);
						Ellipse(hdc, uvPos.x + centPe.x - 4, uvPos.y + centPe.y - 4, uvPos.x + centPe.x + 4, uvPos.y + centPe.y + 4);

					}
					if (SendMessage(_ckBxShowV, BM_GETCHECK, 0, 0) == BST_CHECKED)
					{
						Vector2<float> velocityVec(_pendulum->nGetVelocity().x, _pendulum->nGetVelocity().y);//속도
						
						newPen = CreatePen(PS_SOLID, 3, RGB(255, 255, 0));
						SelectObject(hdc, (HGDIOBJ)newPen);
						MoveToEx(hdc, uvPos.x, uvPos.y, nullptr);
						LineTo(hdc, uvPos.x + velocityVec.x, uvPos.y + velocityVec.y);
						Ellipse(hdc, uvPos.x + velocityVec.x - 4, uvPos.y + velocityVec.y - 4, uvPos.x + velocityVec.x + 4, uvPos.y + velocityVec.y + 4);
					}
					if (SendMessage(_ckBxShowGravity, BM_GETCHECK, 0, 0) == BST_CHECKED)
					{
						Vector2<float> gravityForce(0, g * _pendulum->GetMass());//중력
						
						newPen = CreatePen(PS_SOLID, 3, RGB(128, 128, 128));
						SelectObject(hdc, (HGDIOBJ)newPen);
						MoveToEx(hdc, uvPos.x, uvPos.y, nullptr);
						LineTo(hdc, uvPos.x + gravityForce.x, uvPos.y + gravityForce.y);
						Ellipse(hdc, uvPos.x + gravityForce.x - 4, uvPos.y + gravityForce.y - 4, uvPos.x + gravityForce.x + 4, uvPos.y + gravityForce.y + 4);
					}
					if (SendMessage(_ckBxShowTension, BM_GETCHECK, 0, 0) == BST_CHECKED)
					{
						Vector2<float> centPe(-coefPe * gapX, -coefPe * gapY);//구심력
						centPe *= _pendulum->GetMass();

						float coefT = g * cos(_pendulum->GetAngle()) / _rope->GetLength();
						Vector2<float> tension(-gapX * coefT, -gapY * coefT);//장력
						tension *= _pendulum->GetMass();
						newPen = CreatePen(PS_SOLID, 3, RGB(255, 255, 0));
						SelectObject(hdc, (HGDIOBJ)newPen);
						MoveToEx(hdc, uvPos.x + centPe.x, uvPos.y + centPe.y, nullptr);
						LineTo(hdc, uvPos.x + tension.x + centPe.x, uvPos.y + tension.y + centPe.y);
						Ellipse(hdc, uvPos.x + tension.x + centPe.x - 4, uvPos.y + tension.y + centPe.y - 4, uvPos.x + tension.x + centPe.x + 4, uvPos.y + tension.y + centPe.y + 4);
					}

					SelectObject(hdc, oldPen);
					DeleteObject(newPen);
				}



				EndPaint(hWnd, &ps);
		
				break;
			}
		case WM_KEYDOWN:
			_input->KeyDown(wParam);
			break;
		case WM_KEYUP:
			_input->KeyUp(wParam);
			break;
	}

	return DefWindowProc(hWnd, message, wParam, lParam);
}

void WindowSystem::InitializeControl(HWND hWnd)
{
	_ckBxShowF = CreateWindow(L"Button", L"Net Force", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100, SCREEN_HEIGHT / 20 * 18 - 20, 100, 15, hWnd, (HMENU)CHECKBOX_F, _hInstance, NULL);
	_ckBxShowV = CreateWindow(L"Button", L"Velocity", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100, SCREEN_HEIGHT / 20 * 18, 100, 15, hWnd, (HMENU)CHECKBOX_V, _hInstance, NULL);
	_ckBxShowFu = CreateWindow(L"Button", L"Centrifugal", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100 + 105, SCREEN_HEIGHT / 20 * 18 - 20, 100, 15, hWnd, (HMENU)CHECKBOX_FU, _hInstance, NULL);
	_ckBxShowPe = CreateWindow(L"Button", L"CentriPetal", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100 + 105, SCREEN_HEIGHT / 20 * 18, 100, 15, hWnd, (HMENU)CHECKBOX_PE, _hInstance, NULL);
	_ckBxShowGravity = CreateWindow(L"Button", L"Gravity", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100 + 210, SCREEN_HEIGHT / 20 * 18 - 20, 100, 15, hWnd, (HMENU)CHECKBOX_GRAVITY, _hInstance, NULL);
	_ckBxShowTension = CreateWindow(L"Button", L"Tension", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100 + 210, SCREEN_HEIGHT / 20 * 18, 100, 15, hWnd, (HMENU)CHECKBOX_TENSION, _hInstance, NULL);
	_ckBxStop = CreateWindow(L"Button", L"Stop", WS_CHILD | WS_BORDER | WS_VISIBLE | BS_CHECKBOX | LBS_SORT, SCREEN_WIDTH / 100, SCREEN_HEIGHT / 20 * 18 - 40, 100, 15, hWnd, (HMENU)CHECKBOX_STOP, _hInstance, NULL);

	_scrArmLength = CreateWindow(L"ScrollBar", NULL, WS_CHILD | WS_VISIBLE | SBS_HORZ, SCREEN_WIDTH / 100 + 370, SCREEN_HEIGHT / 20 * 18 - 20, 150, 15, hWnd, (HMENU)SCROLLBAR_ARML, _hInstance, NULL);
	SetScrollRange(_scrArmLength, SB_CTL, ROPE_LENGTH_MIN, ROPE_LENGTH_MAX, TRUE);
	SetScrollPos(_scrArmLength, SB_CTL, 300, TRUE);
	_edArmLength = CreateWindow(L"Edit", L"300", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY, SCREEN_WIDTH / 100 + 315, SCREEN_HEIGHT / 20 * 18 - 20, 50, 15, hWnd, (HMENU)EDIT_ARML, _hInstance, NULL);

	_scrTheta = CreateWindow(L"ScrollBar", NULL, WS_CHILD | WS_VISIBLE | SBS_HORZ, SCREEN_WIDTH / 100 + 370, SCREEN_HEIGHT / 20 * 18, 150, 15, hWnd, (HMENU)SCROLLBAR_THETA, _hInstance, NULL);
	SetScrollRange(_scrTheta, SB_CTL, 0, ANGLE_MAX * 2, TRUE);
	SetScrollPos(_scrTheta, SB_CTL, 120, TRUE);
	_edTheta = CreateWindow(L"Edit", L"60", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY, SCREEN_WIDTH / 100 + 315, SCREEN_HEIGHT / 20 * 18, 50, 15, hWnd, (HMENU)EDIT_THETA, _hInstance, NULL);

	_scrMass = CreateWindow(L"ScrollBar", NULL, WS_CHILD | WS_VISIBLE | SBS_HORZ, SCREEN_WIDTH / 100 + 580, SCREEN_HEIGHT / 20 * 18 - 20, 150, 15, hWnd, (HMENU)SCROLLBAR_MASS, _hInstance, NULL);
	SetScrollRange(_scrMass, SB_CTL, MASS_MIN, MASS_MAX, TRUE);
	SetScrollPos(_scrMass, SB_CTL, 100, TRUE);
	_edMass = CreateWindow(L"Edit", L"10", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY, SCREEN_WIDTH / 100 + 525, SCREEN_HEIGHT / 20 * 18 - 20, 50, 15, hWnd, (HMENU)EDIT_MASS, _hInstance, NULL);

	_scrGravity = CreateWindow(L"ScrollBar", NULL, WS_CHILD | WS_VISIBLE | SBS_HORZ, SCREEN_WIDTH / 100 + 580, SCREEN_HEIGHT / 20 * 18, 150, 15, hWnd, (HMENU)SCROLLBAR_GRAVITY, _hInstance, NULL);
	SetScrollRange(_scrGravity, SB_CTL, GRAVITY_MIN, GRAVITY_MAX, TRUE);
	SetScrollPos(_scrGravity, SB_CTL, 98, TRUE);
	_edGravity = CreateWindow(L"Edit", L"9.8", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY, SCREEN_WIDTH / 100 + 525, SCREEN_HEIGHT / 20 * 18, 50, 15, hWnd, (HMENU)EDIT_GRAVITY, _hInstance, NULL);
}

void WindowSystem::Shutdown()
{
	KillTimer(_hWnd, SIMULATION_FRAME_TIMER);

	Release();

	DestroyWindow(_hWnd);
	_hWnd = NULL;

	UnregisterClass(_szWindowClass, _hInstance);
	_hInstance = NULL;
}

void WindowSystem::Release()
{
	if (_scene)
	{
		//_scene.Release();
		delete _scene;
		_scene = NULL;
	}
	if (_input)
	{
		delete _input;
		_input = NULL;
	}
	if (_rope)
	{
		delete _rope;
		_rope = NULL;
	}
	if (_pendulum)
	{
		//_obj.Release();
		delete _pendulum;
		_pendulum = NULL;
	}
	if (_gravity)
	{
		//_gravity.Release();
		delete _gravity;
		_gravity = NULL;
	}
}

void WindowSystem::ClassLoadString(HINSTANCE hInstance)
{
	LoadStringW(hInstance, IDS_APP_TITLE, _szTitle, MAX_LOADSTRING);
	LoadStringW(hInstance, IDC_MY21021CDYPENDULUMSIMULATION, _szWindowClass, MAX_LOADSTRING);
}

void WindowSystem::MyResisterClass(HINSTANCE hInstance)
{
	WNDCLASSEX wcex;

	wcex.cbSize = sizeof(WNDCLASSEX);

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDC_MY21021CDYPENDULUMSIMULATION));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MY21021CDYPENDULUMSIMULATION);
	wcex.lpszClassName = _szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	RegisterClassExW(&wcex);
}

bool WindowSystem::CreateSystemWindow(int sW, int sH)
{

	_hWnd = CreateWindowW(_szWindowClass, _szTitle, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, 0, sW, sH, nullptr, nullptr, _hInstance, nullptr);

	if (!_hWnd)
		return false;

	ShowWindow(_hWnd, SW_SHOW);
	UpdateWindow(_hWnd);

	return true;
}
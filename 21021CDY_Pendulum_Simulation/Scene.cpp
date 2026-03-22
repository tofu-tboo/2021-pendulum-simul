#include "framework.h"
#include "resource.h"
#include "Scene.h"

Scene::Scene()
{
}

void Scene::ShowObject(HDC& hdc, HINSTANCE hInst, const Pendulum* obj)
{
	HPEN newPen, oldPen;
	newPen = CreatePen(PS_SOLID, 3, RGB(0, 0, 0));
	oldPen = (HPEN)SelectObject(hdc, (HGDIOBJ)newPen);
	MoveToEx(hdc, obj->GetOrigin().x, obj->GetOrigin().y, nullptr);
	LineTo(hdc, obj->GetPosUV().x, obj->GetPosUV().y);
	SelectObject(hdc, oldPen);
	DeleteObject(newPen);


	BITMAP bit;
	HBITMAP oldBit;
	HDC memDC = CreateCompatibleDC(hdc);//새로운 메모리 dc생성(복사할 공간)
	if (pendulumImage == NULL)
	{
		MessageBox(NULL, L"이미지 로드에 실패했습니다.", L"에러", MB_OK);
	}
	else
	{
		oldBit = (HBITMAP)SelectObject(memDC, pendulumImage);//메모리 DC에 원래 정보를 할당, GDI 도구를 사진으로 바꿈
		GetObject(pendulumImage, sizeof(BITMAP), &bit);//사진 자체 정보 저장
		TransparentBlt(hdc, obj->GetPosUV().x - HALF_OF_BMP, obj->GetPosUV().y - HALF_OF_BMP, bit.bmWidth, bit.bmHeight, memDC, 0, 0, bit.bmWidth, bit.bmHeight, RGB(255, 0, 255));
		//BitBlt(hdc, obj.GetPos().x, obj.GetPos().y, bit.bmWidth, bit.bmHeight, memDC, 0, 0, SRCCOPY);
		SelectObject(memDC, oldBit);//메모리 DC원래대로 돌려놓기
	}

	DeleteDC(memDC);//삭제
}

void Scene::LoadBitMap(HINSTANCE hInst)
{
	pendulumImage = LoadBitmap(hInst, MAKEINTRESOURCE(BMP_PENDULUM));
}

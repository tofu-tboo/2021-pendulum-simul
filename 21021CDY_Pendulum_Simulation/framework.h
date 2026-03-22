// header.h: 표준 시스템 포함 파일
// 또는 프로젝트 특정 포함 파일이 들어 있는 포함 파일입니다.
//

#pragma once
#pragma warning(disable:4996)

#include "targetver.h"
#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용을 Windows 헤더에서 제외합니다.
// Windows 헤더 파일
#include <windows.h>
// C 런타임 헤더 파일입니다.
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>

#include <iostream>
#include <cmath>//삼각함수
#include <commdlg.h>
#include <fstream>


#include "Singleton.h"

#pragma comment( lib, "msimg32.lib" )

using namespace std;

#define SIMULATION_FRAME_TIMER		1000
#define CHECKBOX_F					1
#define CHECKBOX_V					2
#define CHECKBOX_FU					3
#define CHECKBOX_PE					4
#define SCROLLBAR_ARML				5
#define EDIT_ARML					6
#define SCROLLBAR_THETA				7
#define EDIT_THETA					8
#define CHECKBOX_GRAVITY			9
#define CHECKBOX_TENSION			10
#define CHECKBOX_STOP				11
#define SCROLLBAR_MASS				12
#define EDIT_MASS					13
#define SCROLLBAR_GRAVITY			14
#define EDIT_GRAVITY				15

#define MAX_LOADSTRING				100
#define MAX_LENGTH					256
#define ALL_KEY_COUNT				256
#define HALF_OF_BMP					28

#define ROPE_LENGTH_MAX				800
#define ROPE_LENGTH_MIN				1
#define ANGLE_MAX					90
#define ANGLE_MIN					-90
#define MASS_MAX					10000
#define MASS_MIN					1
#define GRAVITY_MAX					1000
#define GRAVITY_MIN					1

#define SCREEN_WIDTH				1016
#define SCREEN_HEIGHT				659


#define FRAME_MS					16
#define SIXTEEN_MS_SEC				0.016f
#define PI							3.1415926f
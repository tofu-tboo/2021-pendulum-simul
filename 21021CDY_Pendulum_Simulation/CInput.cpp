#include "framework.h"


#include "CInput.h"

CInput::CInput()
{
	for (int i = 0; i < ALL_KEY_COUNT; i++)
	{
		_keys[i] = false;
	}
}

CInput::~CInput()
{
}

void CInput::KeyDown(unsigned int keyValue)
{
	_keys[keyValue] = true;
}

void CInput::KeyUp(unsigned int keyValue)
{
	_keys[keyValue] = false;
}

bool CInput::IsKeyDowned(unsigned int keyValue)
{
	return _keys[keyValue];
}

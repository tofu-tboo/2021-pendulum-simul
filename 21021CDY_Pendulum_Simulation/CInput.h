#pragma once
class CInput
{
private:
	bool _keys[ALL_KEY_COUNT];
public:
	CInput();
	~CInput();

	void KeyDown(unsigned int keyValue);
	void KeyUp(unsigned int keyValue);
	bool IsKeyDowned(unsigned int keyValue);
};


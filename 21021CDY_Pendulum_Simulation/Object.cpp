#include "framework.h"

#include "Object.h"

Object::Object()
{
	Initialize();

	InitVelocityAcceleration();
}

Object::Object(int x, int y)
{
	Initialize();

	_pos->x = x;
	_pos->y = y;
	InitVelocityAcceleration();

}

Vector2<int>& Object::GetPos()
{
	Vector2<int> vec(_pos->x - HALF_OF_BMP, _pos->y - HALF_OF_BMP);
	return vec;
}

void Object::Translate(Vector2<int>& p)
{
	*_pos += p;
}

void Object::SetAcceleration(Vector2<float>& a)
{
	_acceleration->x = a.x;
	_acceleration->y = a.y;
}

void Object::InitVelocityAcceleration()
{
	_velocity->x = 0;
	_velocity->y = 0;

	_acceleration->x = 0;
	_acceleration->y = 0;
}

Object::~Object()
{
	
	
	
}

void Object::Initialize()
{
	_pos = new Vector2<int>();
	if (!_pos)
	{
		return;
	}
	_velocity = new Vector2<float>();
	if (!_velocity)
	{
		return;
	}
	_acceleration = new Vector2<float>();
	if (!_acceleration)
	{
		return;
	}
}

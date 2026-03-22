#include "framework.h"

#include "Pendulum.h"


Pendulum::Pendulum()
{
	InitOrigin();

	
}

Pendulum::Pendulum(float angle, Rope* r)
{
	InitOrigin();

	_theta0 = fabs(angle);
	_theta = angle;
	_arm = r;

	_mass = 1;

}

Pendulum::~Pendulum()
{

}

Vector2<float>& Pendulum::nGetAcceleration() const
{
	return *_acceleration;
}

void Pendulum::SetAcceleration(Vector2<float>& a)
{
	*_acceleration = a;
}

void Pendulum::AddAcceleration(Vector2<float>& a)
{
	*_acceleration += a;
}

Vector2<float>& Pendulum::nGetVelocity() const
{
	return *_velocity;
}

void Pendulum::AddVelocity(const Vector2<float>& v)
{
	*_velocity += v;
}

void Pendulum::Translate(const Vector2<float>& v)
{
	float gapX = _arm->GetLength() * sin(_theta);
	float gapY = _arm->GetLength() * cos(_theta);

	_theta = atan2(gapX + v.x, gapY + v.y);
	if (_theta > _theta0)
	{
		_theta = _theta0;
	}
	else if (_theta < -_theta0)
	{
		_theta = -_theta0;
	}
}

Vector2<float>& Pendulum::GetPos()
{
	Vector2<float> pos;
	pos.x = _arm->GetLength() * sin(_theta);
	pos.y = _arm->GetLength() * cos(_theta);
	return pos;
}

Vector2<float>& Pendulum::GetPosUV() const
{
	Vector2<float> pos(_arm->GetLength() * sin(_theta) + _origin->x, _arm->GetLength() * cos(_theta) + _origin->y);
	return pos;
}

float Pendulum::GetMass() const
{
	return _mass;
}

void Pendulum::SetMass(float m)
{
	_mass = m;
}

float Pendulum::GetAngle() const
{
	return _theta;
}

void Pendulum::SetAngle(float an)
{
	_theta0 = fabs(an);
	_theta = an;
	_acceleration->x = _velocity->x = 0;
	_acceleration->y = _velocity->y = 0;
}

void Pendulum::SetThisAngle()
{
	_theta0 = fabs(_theta);
	_acceleration->x = _velocity->x = 0;
	_acceleration->y = _velocity->y = 0;
}

float Pendulum::GetMaxAngle() const
{
	return _theta0;
}

float Pendulum::GetArmLength() const
{
	return _arm->GetLength();
}

Vector2<int>& Pendulum::GetOrigin() const
{
	return *_origin;
}


void Pendulum::AddAngle(float an)
{
	_theta += an;
	if (_theta > _theta0)
	{
		_theta = _theta0;
	}
}

void Pendulum::InitOrigin()
{
	_origin = new Vector2<int>;
	if (!_origin)
	{
		return;
	}

	_origin->x = SCREEN_WIDTH / 2;
	_origin->y = 0;

	_acceleration = new Vector2<float>;
	if (!_acceleration)
	{
		return;
	}

	_velocity = new Vector2<float>;
	if (!_velocity)
	{
		return;
	}
}

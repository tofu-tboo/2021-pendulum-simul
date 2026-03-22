#pragma once

#include "Vector2.h"
#include "Rope.h"


class Pendulum
{
private:
	Vector2<int>* _origin;
	Rope* _arm;

	float _theta;
	float _theta0;

	Vector2<float>* _acceleration;
	Vector2<float>* _velocity;
	
	float _mass;
public:
	Pendulum();
	Pendulum(float angle, Rope* r);
	~Pendulum();

	Vector2<float>& nGetAcceleration() const;
	void SetAcceleration(Vector2<float>& a);
	void AddAcceleration(Vector2<float>& a);
	
	Vector2<float>& nGetVelocity() const;
	void AddVelocity(const Vector2<float>& v);
	void Translate(const Vector2<float>& v);
	Vector2<float>& GetPos();
	Vector2<float>& GetPosUV() const;


	float GetMass() const;
	void SetMass(float m);


	float GetAngle() const;
	void SetAngle(float an);
	void SetThisAngle();
	float GetMaxAngle() const;
	float GetArmLength() const;
	Vector2<int>& GetOrigin() const;
	void AddAngle(float an);
private:
	void InitOrigin();
};


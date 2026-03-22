#pragma once

template <typename T>


class Vector2
{
public:
	T x, y;

	Vector2()
	{
		x = 0;
		y = 0;
	}
	Vector2(T xx, T yy)
	{
		x = xx;
		y = yy;
	}

	
	float Magnitude() const
	{
		return sqrt(x * x + y * y);
	}
	Vector2<T>& operator+(const Vector2<T>& b)
	{
		return Vector2<T>(x + b.x, y + b.y);
	}
	void operator+=(const Vector2<T>& b)
	{
		x += b.x;
		y += b.y;
	}
	Vector2<T>& operator-(const Vector2<T>& b)
	{
		return Vector2<T>(x - b.x, y - b.y);
	}
	void operator*=(float n)
	{
		x *= n;
		y *= n;
	}
	Vector2<T>& operator*(float n)
	{
		Vector2<T> vec(x * n, y * n);
		return vec;
	}
	void operator-=(const Vector2<T>& b)
	{
		x -= b.x;
		y -= b.y;
	}

	void operator=(const Vector2<T>& b)
	{
		x = b.x;
		y = b.y;
	}


	
};

#pragma once


class Rope
{
private:
	float _length;
public:
	Rope();
	Rope(float l);

	void SetLength(float n);
	float GetLength() const;
};


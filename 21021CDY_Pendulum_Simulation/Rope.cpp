#include "Rope.h"

Rope::Rope()
{
	_length = 200;
}

Rope::Rope(float l)
{
	_length = l;
}

void Rope::SetLength(float n)
{
	_length = n;
}

float Rope::GetLength() const
{
	return _length;
}

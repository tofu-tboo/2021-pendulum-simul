#include "Gravity.h"

float Gravity::GetG()
{
    return g_Acceleration;
}

Gravity::Gravity()
{
    g_Acceleration = 9.8f;
}

void Gravity::SetG(float a)
{
    g_Acceleration = a;
}

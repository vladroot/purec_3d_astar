#ifndef _VECTOR3_H
#define _VECTOR3_H

#include <stdbool.h>

typedef struct Vector3 Vector3;

struct Vector3
{
    long x;
    long y;
    long z;
};

Vector3 new_Vector3(long x, long y, long z);
bool Vector3_Equals(const Vector3 *v, const Vector3 *other);
long GetVector3Hash(const Vector3 *v, const long hashSize);

#endif
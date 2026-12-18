#include "Vector3.h"

Vector3 new_Vector3(long x, long y, long z)
{
    return (Vector3){x = x, y = y, z = z};
}

bool Vector3_Equals(const Vector3 *v, const Vector3 *other)
{
    return v->x == other->x && v->y == other->y && v->z == other->z;
}

/* 64-bit avalanche: every input bit affects every output bit */
static inline long mix64(long v)
{
    v += 0x9E3779B97F4A7C15ULL; /* golden ratio */
    v = (v ^ (v >> 30)) * 0xBF58476D1CE4E5B9ULL;
    v = (v ^ (v >> 27)) * 0x94D049BB133111EBULL;
    return v ^ (v >> 31);
}

long GetVector3Hash(const Vector3 *v, const long hashSize)
{
    long h = mix64(v->x);
    h = mix64(h ^ mix64(v->y) * 0xD1B54A32D192ED03ULL);
    h = mix64(h ^ mix64(v->z) * 0x9E3779B97F4A7C15ULL);

    return h % hashSize;
}
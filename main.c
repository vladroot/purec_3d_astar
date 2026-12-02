#include <stdio.h>
#include <stdlib.h>
#include "src/Vector3.h"
#include "src/AStar.h"

void HashTableTest()
{
    short *table = malloc(1000 * sizeof(*table));
    Vector3 size = new_Vector3(5, 5, 2);
    for (long x = 0; x < size.x; x++)
        for (long y = 0; y < size.y; y++)
            for (long z = 0; z < size.z; z++)
            {
                short v = 0;
                if (x != 0 && x % 2 == 0 && z == 0 && y < 5)
                    v = 1;
                table[(x * size.y + y) * size.z + z] = v;
            }

    table[(1 * size.y + 1) * size.z + 1] = 1;

    Vector3 start = new_Vector3(0, 0, 0);
    Vector3 goal = new_Vector3(3, 4, 0);
    Vector3 *output = NULL;
    long outputSize = 0;
    output = FindPathV(table, &outputSize, &size, &start, &goal);

    for (long i = 0; i < outputSize; i++)
    {
        printf("%ld, %ld, %ld\n", output[i].x, output[i].y, output[i].z);
    }

    if (output != NULL)
        free(output);
    free(table);
}

int main(int afgc, char **argv)
{
    HashTableTest();

    return 0;
}
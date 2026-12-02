#include <stdio.h>
#include <stdlib.h>
#include "src/AStar.h"

int main(void)
{
    short map[5 * 5 * 2] = {0};
    // obstacles matching main.c pattern
    for (long x = 0; x < 5; x++)
        for (long y = 0; y < 5; y++)
            for (long z = 0; z < 2; z++)
                if (x != 0 && x % 2 == 0 && z == 0 && y < 5)
                    map[(x * 5 + y) * 2 + z] = 1;
    map[(1 * 5 + 1) * 2 + 1] = 1;

    long *path = NULL;
    long pathLen = 0;

    long ret = FindPath(
        map, 5, 5, 2,
        0, 0, 0,
        3, 4, 0,
        &path, &pathLen);

    if (ret != 0)
    {
        printf("No path found\n");
        return 1;
    }

    printf("Path (%ld tuples):\n", pathLen);
    for (long i = 0; i < pathLen; i++)
        printf("%ld, %ld, %ld\n", path[i * 3], path[i * 3 + 1], path[i * 3 + 2]);

    FreePath(path);
    return 0;
}

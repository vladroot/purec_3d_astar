#include <stdio.h>
#include <stdlib.h>
#include "astar.h"

int main(void) {
    /* Match the original test: 5x5x2 grid */
    const long sizeX = 5, sizeY = 5, sizeZ = 2;
    long total = sizeX * sizeY * sizeZ;
    short *map = (short *)calloc(total, sizeof(short));
    if (!map) { fprintf(stderr, "Failed to allocate map\n"); return 1; }

    /* obstacles matching the original pattern */
    for (long x = 0; x < sizeX; x++)
        for (long y = 0; y < sizeY; y++)
            for (long z = 0; z < sizeZ; z++)
                if (x != 0 && x % 2 == 0 && z == 0 && y < sizeY)
                    map[(x * sizeY + y) * sizeZ + z] = 1;
    map[(1 * sizeY + 1) * sizeZ + 1] = 1;

    long *path = NULL;
    long pathLen = 0;

    long ret = FindPathSimple(
        map, sizeX, sizeY, sizeZ,
        0, 0, 0,
        3, 4, 0,
        &path, &pathLen);

    if (ret != 0) {
        printf("No path found\n");
        free(map);
        return 1;
    }

    printf("Path (%ld tuples):\n", pathLen);
    for (long i = 0; i < pathLen; i++)
        printf("%ld, %ld, %ld\n", path[i * 3], path[i * 3 + 1], path[i * 3 + 2]);

    FreePath(path);
    free(map);
    return 0;
}

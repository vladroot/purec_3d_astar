#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern int FindPath(
    const short *map,
    long sizeX, long sizeY, long sizeZ,
    long startX, long startY, long startZ,
    long goalX, long goalY, long goalZ,
    long **outPath, long *outPathLen);

extern void FreePath(long *path);

int main(int afgc, char **argv)
{
    const long sizeX = 2000;
    const long sizeY = 2000;
    const long sizeZ = 1;

    long total = sizeX * sizeY * sizeZ;
    short *map = (short *)calloc(total, sizeof(short));
    if (!map)
    {
        fprintf(stderr, "Failed to allocate map\n");
        return 1;
    }

    // Add a horizontal wall across the middle row with a single gap
    long mid = sizeX / 2;     // row 1000
    long gap_col = sizeY / 2; // col 1000
    for (long c = 0; c < sizeY; c++)
    {
        if (c != gap_col)
        {
            map[(mid * sizeY + c) * sizeZ] = 1;
        }
    }

    // Ensure start and goal are walkable
    map[0] = 0;
    map[((sizeX - 1) * sizeY + (sizeY - 1)) * sizeZ] = 0;

    printf("Grid: %ld x %ld x %ld (%ld cells)\n", sizeX, sizeY, sizeZ, total);
    printf("Start: (0, 0, 0)\n");
    printf("Goal: (%ld, %ld, 0)\n", sizeX - 1, sizeY - 1);

    long *path = NULL;
    long pathLen = 0;

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    long ret = FindPath(
        map, sizeX, sizeY, sizeZ,
        0, 0, 0,
        sizeX - 1, sizeY - 1, 0,
        &path, &pathLen);

    clock_gettime(CLOCK_MONOTONIC, &t1);

    double elapsed = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;

    printf("\n========================================\n");
    printf("RESULT (C library, direct call)\n");
    printf("========================================\n");
    printf("Grid size : %ldx%ldx%ld (%ld cells)\n", sizeX, sizeY, sizeZ, total);
    printf("Time taken: %.4f seconds (%.2f ms)\n", elapsed, elapsed * 1000.0);
    if (ret == 0 && pathLen > 0)
    {
        printf("Path found: %ld steps\n", pathLen);
        printf("Path (first 5): ");
        for (long i = 0; i < 5 && i < pathLen; i++)
            printf("(%ld,%ld,%ld) ", path[i * 3], path[i * 3 + 1], path[i * 3 + 2]);
        printf("\nPath (last 5): ");
        for (long i = pathLen - 5; i < pathLen; i++)
            printf("(%ld,%ld,%ld) ", path[i * 3], path[i * 3 + 1], path[i * 3 + 2]);
        printf("\n");
        FreePath(path);
    }
    else
    {
        printf("No path found (ret=%ld)\n", ret);
    }
    printf("========================================\n");

    free(map);
    return 0;
}
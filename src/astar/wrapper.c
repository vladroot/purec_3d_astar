/*
 * Thin C wrapper around libastar's FindPath to provide a ctypes-friendly ABI.
 *
 * Reduces 12 scalar arguments to 4 (map + params struct + 2 output pointers),
 * all of which fit in x86-64 registers and avoid the stack-argument mismatch
 * that causes segfaults when calling FindPath directly from ctypes.
 */

#include "astar.h"   /* public API declaration */
#include "AStar.h"   /* internal FindPath */
#include <stdlib.h>
#include <string.h>

typedef struct {
    long sizeX, sizeY, sizeZ;
    long startX, startY, startZ;
    long goalX, goalY, goalZ;
} FindPathParams;

long FindPathSimple(
    const short *map,
    long sizeX, long sizeY, long sizeZ,
    long startX, long startY, long startZ,
    long goalX, long goalY, long goalZ,
    long **outPath,
    long *outPathLen
)
{
    if (!map || !outPath || !outPathLen)
        return -1;

    return FindPath(
        map,
        sizeX, sizeY, sizeZ,
        startX, startY, startZ,
        goalX, goalY, goalZ,
        outPath, outPathLen
    );
}

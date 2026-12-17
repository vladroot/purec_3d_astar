#ifndef ASTAR_PUBLIC_H
#define ASTAR_PUBLIC_H

#include <stddef.h>

/**
 * FindPathSimple - Public C API for A* pathfinding.
 *
 * Finds a path on a 2D or 3D grid using the A* algorithm.
 *
 * @param map       Flat array of short values, indexed as (x*sizeY + y)*sizeZ + z.
 *                  0 = walkable, non-zero = blocked/obstacle.
 * @param sizeX,Y,Z Grid dimensions.
 * @param startX,Y,Z Start coordinate.
 * @param goalX,Y,Z Goal coordinate.
 * @param outPath   Output: allocated flat array of long [x0,y0,z0, x1,y1,z1, ...].
 *                  Caller must free with FreePath().
 * @param outPathLen Output: number of tuples (path length).
 * @return 0 on success, -1 on failure (no path, allocation error, invalid args).
 */
long FindPathSimple(
    const short *map,
    long sizeX, long sizeY, long sizeZ,
    long startX, long startY, long startZ,
    long goalX, long goalY, long goalZ,
    long **outPath,
    long *outPathLen
);

/**
 * FreePath - Frees memory allocated by FindPathSimple for outPath.
 */
void FreePath(long *path);

#endif /* ASTAR_PUBLIC_H */

#ifndef ASTAR_H
#define ASTAR_H

#include "Vector3.h"
#include "PathNode.h"
#include "PathNodeList.h"

Vector3 *FindPathV(const short *map, long *outputSize, const Vector3 *size, const Vector3 *start, const Vector3 *goal);

/**
 * FindPath - C-callable entry point for language bindings (e.g. Python via ctypes).
 *
 * @param map       Flat array of short, indexed as (x*sizeY + y)*sizeZ + z. 0 = free, non-0 = blocked.
 * @param sizeX,Y,Z Grid dimensions.
 * @param startX,Y,Z Start coordinate.
 * @param goalX,Y,Z Goal coordinate.
 * @param outPath   Output: allocated flat array of long [x0,y0,z0, x1,y1,z1, ...]. Caller must free with FreePath().
 * @param outPathLen Output: number of tuples (path length).
 * @return 0 on success, -1 on failure (no path, allocation error).
 */
long FindPath(
    const short *map,
    long sizeX, long sizeY, long sizeZ,
    long startX, long startY, long startZ,
    long goalX, long goalY, long goalZ,
    long **outPath,
    long *outPathLen);

/**
 * FreePath - frees memory allocated by FindPath for outPath.
 */
void FreePath(long *path);

static double Distance(const Vector3 *start, const Vector3 *end);
static long GetHeuristicPathLength(const Vector3 *start, const Vector3 *goal);
static PathNode *GetBestNode(PathNodeList *pathNodeList);
static Vector3 *GetPathForNode(PathNode *pathNode, long *outputSize);
static void FillNeighbours(PathNodeList *list, const short *map, const Vector3 *size, const PathNode *pathNode, const Vector3 *goal);

#endif
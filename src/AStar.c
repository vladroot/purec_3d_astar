#include "AStar.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "PathNode.h"
#include "PathNodeList.h"

static Vector3 *FindPathV(const short *map, long *outputSize, const Vector3 *size, const Vector3 *start, const Vector3 *goal)
{
    Vector3 *output = NULL;
    (*outputSize) = 0;
    PathNodeList *closedSet = new_PathNodeList(NULL);
    PathNode *node = new_PathNode(*start);
    node->heuristicEstimatePathLength = GetHeuristicPathLength(start, goal);
    PathNodeList *openSet = new_PathNodeList(node);

    PathNodeList *neighbours = new_PathNodeList(NULL);

    while (openSet->size != 0)
    {
        PathNode *currentNode = GetBestNode(openSet);
        if (Vector3_Equals(&currentNode->position, goal))
        {
            output = GetPathForNode(currentNode, outputSize);
            break;
        }

        openSet->vt->Remove(openSet, currentNode);
        closedSet->vt->Add(closedSet, currentNode);

        FillNeighbours(neighbours, map, size, currentNode, goal);
        for (PathNodeItem *pni = neighbours->head; pni != NULL; pni = pni->next)
        {
            bool skip = false;
            for (PathNodeItem *cpni = closedSet->head; cpni != NULL; cpni = cpni->next)
            {
                if (pni->pathNode->vt->Equals(pni->pathNode, cpni->pathNode))
                {
                    skip = true;
                    break;
                }
            }

            if (skip)
                continue;

            PathNode *openNode = NULL;
            for (PathNodeItem *opni = openSet->head; opni != NULL; opni = opni->next)
            {
                if (opni->pathNode->vt->Equals(opni->pathNode, pni->pathNode))
                {
                    openNode = opni->pathNode;
                    break;
                }
            }

            if (openNode == NULL)
            {
                openSet->vt->Add(openSet, pni->pathNode);
                // we clear the list after the loop is finished
                // need to preserve the node we saved into openset
                pni->pathNode = NULL;
            }
            else if (openNode->pathLengthFromStart > pni->pathNode->pathLengthFromStart)
            {
                openNode->cameFrom = currentNode;
                openNode->pathLengthFromStart = pni->pathNode->pathLengthFromStart;
            }
        }
        neighbours->vt->Clear(neighbours);
    }

    delete_PathNodeList(openSet);
    delete_PathNodeList(closedSet);
    delete_PathNodeList(neighbours);
    return output;
}

static double Distance(const Vector3 *start, const Vector3 *end)
{
    long vecty = end->x - start->x;
    long vectx = end->y - start->y;
    long vectz = end->z - start->z;
    return sqrt(vectx * vectx + vecty * vecty + vectz * vectz);
}

static long GetHeuristicPathLength(const Vector3 *start, const Vector3 *goal)
{
    return abs(goal->x - start->x) + abs(goal->y - start->y) + abs(goal->z - start->z);
}

static PathNode *GetBestNode(PathNodeList *list)
{
    PathNode *result = NULL;
    double f = __DBL_MAX__;
    for (PathNodeItem *pni = list->head; pni != NULL; pni = pni->next)
    {
        PathNode *node = pni->pathNode;
        double estim = node->vt->EstimateFullPathLength(node);
        if (estim < f)
        {
            f = estim;
            result = node;
        }
    }
    return result;
}

static Vector3 *GetPathForNode(PathNode *pathNode, long *outputSize)
{
    (*outputSize) = 0;
    if (pathNode == NULL)
        return NULL;

    PathNode *currentNode = pathNode;
    long size = (long)(pathNode->pathLengthFromStart + 1);
    (*outputSize) = size;
    Vector3 *output = malloc((*outputSize) * sizeof(Vector3));
    currentNode = pathNode;
    for (long i = size - 1; currentNode != NULL; i--)
    {
        output[i] = currentNode->position;
        currentNode = currentNode->cameFrom;
    }

    return output;
}

static void FillNeighbours(PathNodeList *list, const short *map, const Vector3 *size, const PathNode *pathNode, const Vector3 *goal)
{
    Vector3 neighborPoints[6];
    neighborPoints[0] = new_Vector3(pathNode->position.x + 1, pathNode->position.y, pathNode->position.z);
    neighborPoints[1] = new_Vector3(pathNode->position.x - 1, pathNode->position.y, pathNode->position.z);
    neighborPoints[2] = new_Vector3(pathNode->position.x, pathNode->position.y + 1, pathNode->position.z);
    neighborPoints[3] = new_Vector3(pathNode->position.x, pathNode->position.y - 1, pathNode->position.z);
    neighborPoints[4] = new_Vector3(pathNode->position.x, pathNode->position.y, pathNode->position.z + 1);
    neighborPoints[5] = new_Vector3(pathNode->position.x, pathNode->position.y, pathNode->position.z - 1);

    // process right/left/up/down/forward/back tiles
    for (int i = 0; i < 6; i++)
    {
        bool occupied = neighborPoints[i].x < 0 || neighborPoints[i].y < 0 || neighborPoints[i].z < 0 ||
                        neighborPoints[i].x >= size->x || neighborPoints[i].y >= size->y || neighborPoints[i].z >= size->z;
        if (occupied)
            continue;

        short data = map[(neighborPoints[i].x * size->y + neighborPoints[i].y) * size->z + neighborPoints[i].z];
        if (data != 0)
            continue;

        PathNode *freeNeighbor = new_PathNode(neighborPoints[i]);
        freeNeighbor->cameFrom = pathNode;
        freeNeighbor->pathLengthFromStart = pathNode->pathLengthFromStart + Distance(&pathNode->position, &neighborPoints[i]);
        freeNeighbor->heuristicEstimatePathLength = GetHeuristicPathLength(&neighborPoints[i], goal);

        list->vt->Add(list, freeNeighbor);
    }
}

int FindPath(
    const short *map,
    long sizeX, long sizeY, long sizeZ,
    long startX, long startY, long startZ,
    long goalX, long goalY, long goalZ,
    long **outPath,
    long *outPathLen)
{
    if (map == NULL || outPath == NULL || outPathLen == NULL)
        return -1;

    *outPath = NULL;
    *outPathLen = 0;

    Vector3 size = new_Vector3(sizeX, sizeY, sizeZ);
    Vector3 start = new_Vector3(startX, startY, startZ);
    Vector3 goal = new_Vector3(goalX, goalY, goalZ);

    long outputSize = 0;
    Vector3 *path = FindPathV(map, &outputSize, &size, &start, &goal);

    if (path == NULL || outputSize == 0)
    {
        return -1;
    }

    *outPath = malloc((size_t)(outputSize * 3) * sizeof(long));
    if (*outPath == NULL)
    {
        free(path);
        return -1;
    }

    for (long i = 0; i < outputSize; i++)
    {
        (*outPath)[i * 3 + 0] = path[i].x;
        (*outPath)[i * 3 + 1] = path[i].y;
        (*outPath)[i * 3 + 2] = path[i].z;
    }

    *outPathLen = outputSize;
    free(path);
    return 0;
}

void FreePath(long *path)
{
    free(path);
}
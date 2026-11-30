#include "AStar.h"
#include <math.h>
#include <stdlib.h>
#include "PathNode.h"
#include "Vector3List.h"
#include "PathNodeList.h"

Vector3List *FindPath(HashmapV3 *map, const Vector3 *border, const Vector3 *start, const Vector3 *goal)
{
    PathNodeList *closedSet = new_PathNodeList(NULL);
    PathNode *node = new_PathNode(*start);
    PathNodeLink *allPathNodes = NULL;
    allPathNodes = CreateNextPathNodeLink(allPathNodes, node);
    node->heuristicEstimatePathLength = GetHeuristicPathLength(start, goal);
    PathNodeList *openSet = new_PathNodeList(node);

    PathNodeList *neighbours = new_PathNodeList(NULL);

    while (openSet->size != 0)
    {
        PathNode *currentNode = GetBestNode(openSet);
        if (Vector3_Equals(&currentNode->position, goal))
        {
            Vector3List *pathList = GetPathForNode(currentNode);
            FreePathNodes(allPathNodes);
            return pathList;
        }

        openSet->vt->Remove(openSet, currentNode);
        closedSet->vt->Add(closedSet, currentNode);

        FillNeighbours(neighbours, allPathNodes, map, border, currentNode, goal);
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
                openSet->vt->Add(openSet, pni->pathNode);
            else if (openNode->pathLengthFromStart > pni->pathNode->pathLengthFromStart)
            {
                openNode->cameFrom = currentNode;
                openNode->pathLengthFromStart = pni->pathNode->pathLengthFromStart;
            }
        }
    }

    FreePathNodes(allPathNodes);

    return NULL;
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
    float f = __FLT_MAX__;
    for (PathNodeItem *pni = list->head; pni != NULL; pni = pni->next)
    {
        PathNode *node = pni->pathNode;
        float estim = node->vt->EstimateFullPathLength(node);
        if (estim < f)
        {
            f = estim;
            result = node;
        }
    }
    return result;
}

static Vector3List *GetPathForNode(PathNode *pathNode)
{
    if (pathNode == NULL)
        return NULL;

    Vector3List *result = NULL;
    PathNode *currentNode = pathNode;
    while (currentNode != NULL)
    {
        if (result == NULL)
            result = new_Vector3List(currentNode->position);
        else
            result->Add(&result, currentNode->position);

        currentNode = currentNode->cameFrom;
    }
    // result.Reverse();
    return result;
}

static void FillNeighbours(PathNodeList *list, PathNodeLink *allPathNodes, HashmapV3 *map, const Vector3 *border, const PathNode *pathNode, const Vector3 *goal)
{
    list->vt->Clear(list);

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
                        neighborPoints[i].x >= border->x || neighborPoints[i].y >= border->y || neighborPoints[i].z >= border->z;
        if (occupied)
            continue;

        HashmapDataslot *hmds = map->vt->GetItem(map, &neighborPoints[i]);
        if (hmds != NULL && hmds->value != 0)
            continue;

        PathNode *freeNeighbor = new_PathNode(neighborPoints[i]);

        allPathNodes = CreateNextPathNodeLink(allPathNodes, freeNeighbor);

        freeNeighbor->cameFrom = pathNode;
        freeNeighbor->pathLengthFromStart = pathNode->pathLengthFromStart + Distance(&pathNode->position, &neighborPoints[i]);
        freeNeighbor->heuristicEstimatePathLength = GetHeuristicPathLength(&neighborPoints[i], goal);

        list->vt->Add(list, freeNeighbor);
    }
}

static PathNodeLink *CreateNextPathNodeLink(PathNodeLink *link, const PathNode *node)
{
    if (link == NULL)
    {
        link = malloc(sizeof(*link));
        link->pathNode = node;
        link->next = NULL;
        return link;
    }

    PathNodeLink *result = malloc(sizeof(*link));
    result->next = link;
    result->pathNode = node;
    return result;
}

static void FreePathNodes(PathNodeLink *link)
{
    while (link != NULL)
    {
        delete_PathNode(link->pathNode);
        PathNodeLink *tmp = link->next;
        free(link);
        link = tmp;
    }
}
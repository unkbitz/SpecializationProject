#pragma once
#include "MapManager.h"

struct Node
{
    Point position;
    std::shared_ptr<Node> parent;
    float gCost = 0.0f;
    float hCost = 0.0f;
    float fCost() const { return gCost + hCost; }
};

class Pathfining
{
public:
    static std::vector<Point> AStarPath(const MapManager& map, Point start, Point goal, int agentID);
    static std::vector<Point> ReconstructPath(std::shared_ptr<Node> goalNode);
    static std::vector<std::shared_ptr<Node>> GetNeighbors(const MapManager& map, const std::shared_ptr<Node>& currentNode);

};

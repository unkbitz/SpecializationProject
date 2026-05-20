#include "Game.h"

std::vector<Point> Pathfining::AStarPath(const MapManager& map, Point start, Point goal, int agentID)
{
    std::vector<std::shared_ptr<Node>> openList;
    std::vector<std::shared_ptr<Node>> closedList;

    // Create startNode
    auto startNode = std::make_shared<Node>();
    startNode->position = start;
    startNode->parent = nullptr;
    startNode->gCost = 0;
    startNode->hCost = std::abs(goal.x - start.x) + std::abs(goal.y - start.y); // Manhattan distance
    // Add the start node to the open list
    openList.push_back(startNode);

    // While openList is not empty:
    while (!openList.empty())
    {
        // Find the node with the lowest fCost
        auto currentIt = std::min_element(openList.begin(), openList.end(), [&](const std::shared_ptr<Node>& a, const std::shared_ptr<Node>& b) {
            float fa = a->fCost();
            float fb = b->fCost();
            if (fa != fb)
            {
                return fa < fb;
            }
            
            // tie-breaking
            if (a->hCost != b->hCost)
            {
                return a->hCost < b->hCost;
            }

            // final tie-breakin
            // the chosen numbers are large prime multipliers traditionally used to poroduce a stable and well-distrubuted ordering
            // agentID is used to include a variation between agents
            return ((a->position.x * 73856093) ^ (a->position.y * 19349663) ^ agentID) < ((b->position.x * 73856093) ^ (b->position.y * 19349663) ^ agentID);
            });

        // Create currentNode and set it to point to the node with lowest fCost in openList
        std::shared_ptr<Node> currentNode = *currentIt;

        // Remove currentIt from openList, and add currentNode to closedList
        closedList.push_back(currentNode);
        openList.erase(currentIt);

       
        // Check if currentNode is the goal node
        if (currentNode->position == goal)
        {
            // Reconstruct path
            return ReconstructPath(currentNode);            
        }

        // Get all neighbors of the current node
        std::vector<std::shared_ptr<Node>> neighbors = GetNeighbors(map, currentNode);
        // Iterate over each neighbor
        for (auto& neighbor : neighbors)
        {
            // Skip if the neighbor is in the closed list
            if (std::find_if(closedList.begin(), closedList.end(),
                [&](const std::shared_ptr<Node>& n) { return n->position == neighbor->position; }) != closedList.end())
            {
                continue;
            }

            // Check if the neighbor is in the open list
            auto openIt = std::find_if(openList.begin(), openList.end(),
                [&](const std::shared_ptr<Node>& n)
                {
                    return n->position == neighbor->position;
                });

            if (openIt != openList.end())
            {
                // If the neighbor is already in the open list, update it if this path is better
                float newGCost = currentNode->gCost + ((neighbor->position.x != currentNode->position.x &&
                    neighbor->position.y != currentNode->position.y) ? 1.4f : 1.0f);
                if (newGCost < (*openIt)->gCost)
                {
                    (*openIt)->gCost = newGCost;
                    (*openIt)->parent = currentNode;
                }
            }
            else
            {
                // Compute gCost and hCost for the neighbor
                neighbor->gCost = currentNode->gCost + ((neighbor->position.x != currentNode->position.x &&
                    neighbor->position.y != currentNode->position.y) ? 1.4f : 1.0f);
                neighbor->hCost = std::abs(goal.x - neighbor->position.x) + std::abs(goal.y - neighbor->position.y);
                neighbor->parent = currentNode;

                // Add the neighbor to the open list
                openList.push_back(neighbor);
            }
        }
    }
    return {};
}

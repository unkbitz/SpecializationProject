#include "Pathfinding.h"

std::vector<Point> Pathfining::ReconstructPath(std::shared_ptr<Node> goalNode)
{
	std::vector<Point> path;
	// Start with the goal node
	std::shared_ptr<Node> current = goalNode;

	// If a node's parent is itself
	if (current == current->parent)
	{
		std::cout << "Node's parent should not be itself!" << std::endl;
	}
	// Traverse from the goal node back to the start node using the parent pointers
	// Avoid infinit loop if a node's parent is itself don't continue
	while (current != nullptr && current->parent != current)
	{
		// Add the current node's position to the path
		path.push_back(current->position);
		// Move to the parent node
		current = current->parent;
	}

	// Reverse the path to make it go from start to goal
	std::reverse(path.begin(), path.end());

	// Return the reconstructed path
	return path;
}

std::vector<std::shared_ptr<Node>> Pathfining::GetNeighbors(const MapManager& map, const std::shared_ptr<Node>& currentNode)
{
	std::vector<std::shared_ptr<Node>> neighbors;
	int x = currentNode->position.x;
	int y = currentNode->position.y;

	const std::vector<std::pair<int, int>> directions = {
		{0, -1}, {0, 1}, {-1, 0}, {1, 0},  // Cardinal (Up, Down, Left, Right)
		{-1, -1}, {1, -1}, {-1, 1}, {1, 1} // Diagonal (Top-left, Top-right, Bottom-left, Bottom-right)
	};

	for (auto [dx, dy] : directions)
	{
		int nx = x + dx; // New X
		int ny = y + dy; // New Y

		// Skip out-of-bounds tiles
		if (nx < 0 || nx >= map.GetWidth() || ny < 0 || ny >= map.GetHeight())
		{
			continue;
		}

		// Skip non-walkable tiles
		if (!map.IsWalkable(nx, ny))
		{
			continue;
		}

		// Handle corner cutting for diagonal moves
		if (dx != 0 && dy != 0) // If moving diagonally
		{
			if (!map.IsWalkable(x + dx, y) || !map.IsWalkable(x, y + dy))
				continue; // Skip this diagonal move
		}

		// Create the neighbor node
		auto neighbor = std::make_shared<Node>();
		neighbor->position = Point(nx, ny);
		neighbors.push_back(neighbor);
	}
	// Return the list of neighbors
	return neighbors;
}

#include "MapManager.h"
#include "Pathfinding.h"
#include "Game.h"

MapManager::MapManager(const std::string& filename) :
	mapFilename(filename), width(0), height(0) {
}

char MapManager::GetTile(int x, int y) const
{
	if (x < 0 || x >= width || y < 0 || y >= height) return 'X'; // outside of map is treated like walls
	return grid[y][x];
}

Point MapManager::FindClosestTile(char tile, Point from, const std::vector<uint8_t>& visited) const
{
	Point best{ -1, -1 };
	int bestDist = INT_MAX;
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			if (!visited[y * width + x]) continue;
			if (grid[y][x] != tile) continue;
			int d = abs(x - from.x) + abs(y - from.y);
			if (d < bestDist)
			{ 
				bestDist = d; 
				best = Point(x, y);
			}
		}
	}
	return best;
}

bool MapManager::LoadMap()
{
	std::ifstream file(mapFilename);
	if (!file)
	{
		return false;
	}

	grid.clear();
	std::string line;
	int y = 0;

	while (std::getline(file, line))
	{
		std::vector<char> row(line.begin(), line.end());
		grid.push_back(row);

		for (int x = 0; x < row.size(); x++)
		{
			if (row[x] == '0') agentStartPos.push_back(Point(x, y));
			else if (row[x] == 'E') enemyStartPos.push_back(Point(x, y));
		}
		y++;
	}

	height = grid.size();
	width = height > 0 ? grid[0].size() : 0;
	file.close();
	if(!headless)
	{
		for (const auto& row : grid)
		{
			for (char tile : row)
			{
				std::cout << tile;
			}
			std::cout << std::endl;
		}
	}
	return true;
}

void MapManager::RenderMap(const std::vector<uint8_t>* visited)
{
	// Loop through rows
	for (int y = 0; y < height; y++)
	{
		// Loop through columns
		for (int x = 0; x < width; x++)
		{
			// Top-left corner of tile
			Vector2f pos(x * TILE_SIZE, y * TILE_SIZE);
			char tile = grid[y][x];


			bool hidden = false;
			if (visited)
			{
				int idx = y * width + x;
				hidden = ((*visited)[idx] == 0);
			}

			if (hidden && tile != 'X')
			{
				// okänt område
				Play::DrawRect(pos, { pos.x + TILE_SIZE, pos.y + TILE_SIZE }, Play::cGrey, true);
				continue;
			}
			else

			{
				// Draw tiles based on grid values
				if (tile == 'X')
				{
					Play::DrawRect(pos, { pos.x + TILE_SIZE, pos.y + TILE_SIZE }, Play::cBlack, true); // Wall	
				}
				else if (tile == 'W')
				{
					Play::DrawRect(pos, { pos.x + TILE_SIZE, pos.y + TILE_SIZE }, Play::cBlue, true); // Drinking place also walkable
					Play::DrawDebugText({ pos.x + TILE_SIZE / 2, pos.y + TILE_SIZE / 2 }, "W", Play::cBlack);
				}
				else if (tile == 'F')
				{
					Play::DrawRect(pos, { pos.x + TILE_SIZE, pos.y + TILE_SIZE }, Play::cOrange, true); // Feeding place also walkable
					Play::DrawDebugText({ pos.x + TILE_SIZE / 2, pos.y + TILE_SIZE / 2 }, "F", Play::cBlack);
				}
				else if (tile == 'R')
				{
					Play::DrawRect(pos, { pos.x + TILE_SIZE, pos.y + TILE_SIZE }, Play::cYellow, true); // Resting place also walkable
					Play::DrawDebugText({ pos.x + TILE_SIZE / 2, pos.y + TILE_SIZE / 2 }, "R", Play::cBlack);
				}
				else
				{
					Play::DrawRect(pos, { pos.x + TILE_SIZE, pos.y + TILE_SIZE }, Play::cWhite, true); // Walkable space
				}
			}
		}
	}
}

void MapManager::RenderAgent(const Point AgentPos, const NPCControlSystem NPCSystem)
{
	if (NPCSystem == NPCControlSystem::FSM)
	{
		Vector2f a(AgentPos.x * TILE_SIZE, AgentPos.y * TILE_SIZE);
		Play::DrawCircle({ a.x + TILE_SIZE / 2, a.y + TILE_SIZE / 2, }, TILE_SIZE / 2, Play::cMagenta);
	}
	else if (NPCSystem == NPCControlSystem::UBC)
	{
		Vector2f a(AgentPos.x * TILE_SIZE, AgentPos.y * TILE_SIZE);
		Play::DrawCircle({ a.x + TILE_SIZE / 2, a.y + TILE_SIZE / 2, }, TILE_SIZE / 2, Play::cCyan);
	}
}

void MapManager::RenderEnemy(const Point enemyPos)
{
		Vector2f a(enemyPos.x * TILE_SIZE, enemyPos.y * TILE_SIZE);
		Play::DrawCircle({ a.x + TILE_SIZE / 2, a.y + TILE_SIZE / 2, }, TILE_SIZE / 2, Play::cRed);
}

bool MapManager::IsWalkable(int x, int y) const
{
	if (x < 0 || x >= width || y < 0 || y >= height)
	{
		// Out of bounds
		return false;
	}
	if (grid[y][x] == '0' || grid[y][x] == 'S' || grid[y][x] == 'E' || grid[y][x] == 'F' || grid[y][x] == 'R' || grid[y][x] == 'W')
	{
		return true;
	}
	else
	{
		return false;
	}
}

int MapManager::CountWalkables() const
{
	int count = 0;
	for (int y = 0; y < height; y++)
	{
		// Loop through columns
		for (int x = 0; x < width; x++)
		{
			if (IsWalkable(x, y))
			{
				count++;
			}
		}
	}
	return count;
}



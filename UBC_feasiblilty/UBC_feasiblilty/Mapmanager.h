#pragma once
#ifndef MAP_MANAGER
#define MAP_MANAGER

#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include "Play.h"
#include "Types.h"
#include "Constants.h"

class MapManager
{
public:
	MapManager(const std::string& filename);
	char GetTile(int x, int y) const;
	Point FindClosestTile(char tile, Point from, const std::vector<uint8_t>& visited) const;
	bool LoadMap();
	void RenderMap(const std::vector<uint8_t>* visited = nullptr);
	void RenderAgent(const Point AgentPos, const NPCControlSystem NPCSystem);
	void RenderEnemy(const Point enemyPos);
	bool IsWalkable(int x, int y) const;
	std::vector<Point> GetAgentStartPos() const { return agentStartPos; }
	std::vector<Point> GetEnemyStartPos() const { return enemyStartPos; }
	Point GetGoalPos() const { return goalPos; }
	int GetWidth() const { return width; }
	int GetHeight() const { return height; }
	Point GetTileFromMouse(int mx, int my) { return { mx / TILE_SIZE, my / TILE_SIZE }; }
	int CountWalkables() const;
private:
	std::vector<std::vector<char>> grid;
	std::string mapFilename;
	int width;
	int height;
	std::vector<Point> agentStartPos;
	std::vector<Point> enemyStartPos;
	Point goalPos{ 0, 0 };
};

#endif

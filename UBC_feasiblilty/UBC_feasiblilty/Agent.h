#pragma once
#include "Types.h"
#include "Enemy.h"
#include "Constants.h"
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

class MapManager;

class Agent
{
	int m_hunger = 0;
	int m_energy = 100;
	int m_thirst = 0;
	int m_id;
	Point m_pos;
	NPCControlSystem m_ctrlSystem;
	Action m_action;
	std::vector<uint8_t> m_visited;
	int m_mapW = 0;
	int m_mapH = 0;
	Point m_enemyPos;
	std::vector<Point> m_path;
	int m_pathIndex;
	Point m_lastGoal;
	std::vector<int> m_seen;
	int m_seenstamp = 1;
public:
	Agent(NPCControlSystem ctrlSystem, Point startPos);
	void SetPos(Point newPoint) { this->m_pos = newPoint; }
	void SetCtrlSystem(NPCControlSystem ctrlSystem) { this->m_ctrlSystem = ctrlSystem; }
	void SetAction(Action action) { this->m_action = action; }
	void SetID(int ID) { this->m_id = ID; }
	void SetEnemyPos(Point enemyPos) { this->m_enemyPos = enemyPos; }

	void Eat();
	void Rest();
	void Drink();
	void MoveToFood(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved);
	void MoveToRest(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved);
	void MoveToWater(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved);
	void Avoid(const MapManager& map);
	void Idle(const MapManager& map);
	void Explore(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved);

	void UpdateStateVariables();
	bool TryReserve(const MapManager& map, Point point, std::vector<int>& reserved);
	bool PickSideStep(const MapManager& map, std::vector<int>& reserved, Point& to);
	void StepToGoalAStar(Point target, const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved);

	const Point& GetEnemyPos() const{ return this->m_enemyPos; }
	const int& GetThirst() const { return this->m_thirst; }
	const int& GetHunger() const { return this->m_hunger; }
	const int& GetEnergy() const { return this->m_energy; }
	const Point& GetPos() const { return this->m_pos; }
	const int& GetID() const { return this->m_id; }
	const NPCControlSystem& GetCtrlSystem() const { return this->m_ctrlSystem; }
	const Action& GetAction() const { return this->m_action; }
	std::string GetCtrlSystemString() const;
	std::string GetActionString() const;
	std::vector<uint8_t>& GetVisited() { return m_visited; }
	int GetVisitedCount() const { return std::count(m_visited.begin(), m_visited.end(), uint8_t{ 1 }); }

	void InitVisited(int w, int h);
	void MarkVisited(int x, int y, int mapW) { m_visited[y * mapW + x] = 1; }
	bool Isvisited(int x, int y, int mapW) const { return m_visited[y * mapW + x] != 0; }
	Point FindClosestUnvisited(const MapManager& map);
	bool AllDiscovered(int totalTiles) const;
};
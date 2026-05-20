#pragma once
#include "Types.h"
#include <vector>
class MapManager;
class Agent;

class Enemy
{
	Point m_pos;
	Point m_target;
	bool m_targetfound = false;
public:

	Enemy(Point startPos) : m_pos(startPos) {};
	void Patrol(const MapManager& map, const std::vector<Agent>& agents, int step);
	const Point& GetPos() const { return this->m_pos; }
};
#include "Agent.h"
#include <algorithm>
#include <random>

#include "MapManager.h"
#include "Pathfinding.h"


Agent::Agent(NPCControlSystem ctrlSystem, Point startPos) : m_ctrlSystem(ctrlSystem), m_pos(startPos){}

void Agent::Eat()
{
	this->m_hunger -= 35;
	this->m_hunger = std::max(0, std::min(100, this->m_hunger));
}

void Agent::Rest()
{
	this->m_energy += 20;
	this->m_energy = std::max(0, std::min(100, this->m_energy));
}

void Agent::Drink()
{
	this->m_thirst -= 50;
	this->m_thirst = std::max(0, std::min(100, this->m_thirst));
}

void Agent::MoveToFood(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved)
{
	Point target = map.FindClosestTile('F', this->m_pos, m_visited);
	if (target.x == -1)  // no visited food found
	{
		Explore(map, agents, reserved);
		return;
	}

	// using A* movement
	StepToGoalAStar(target, map, agents, reserved);

}

void Agent::MoveToRest(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved)
{
	Point target = map.FindClosestTile('R', this->m_pos, m_visited);
	
	if (target.x == -1)  // no visited rest found
	{
		Explore(map, agents, reserved);
		return;
	}

	// using A* movement
	StepToGoalAStar(target, map, agents, reserved);
}

void Agent::MoveToWater(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved)
{
	Point target = map.FindClosestTile('W', this->m_pos, m_visited);

	if (target.x == -1)  // no visited water found
	{
		Explore(map, agents, reserved);
		return;
	}

	// using A* movement
	StepToGoalAStar(target, map, agents, reserved);
}

// Avoiding means moving to a random position amost the 3 tiles furtherst away from the enemy
void Agent::Avoid(const MapManager& map)
{
	Point danger = m_enemyPos;
	std::vector<Point> suggestedNexts;

	if (danger.x > m_pos.x && danger.y > m_pos.y)
	{
		Point next1 = { m_pos.x, m_pos.y - 1 };
		Point next2 = { m_pos.x - 1, m_pos.y };
		Point next3 = { m_pos.x - 1, m_pos.y - 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x > m_pos.x && danger.y < m_pos.y)
	{
		Point next1 = { m_pos.x, m_pos.y + 1 };
		Point next2 = { m_pos.x - 1, m_pos.y };
		Point next3 = { m_pos.x - 1, m_pos.y + 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x < m_pos.x && danger.y > m_pos.y)
	{
		Point next1 = { m_pos.x, m_pos.y - 1 };
		Point next2 = { m_pos.x + 1, m_pos.y };
		Point next3 = { m_pos.x + 1, m_pos.y - 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x < m_pos.x && danger.y < m_pos.y)
	{
		Point next1 = { m_pos.x, m_pos.y + 1 };
		Point next2 = { m_pos.x + 1, m_pos.y };
		Point next3 = { m_pos.x + 1, m_pos.y + 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x > m_pos.x && danger.y == m_pos.y)
	{
		Point next1 = { m_pos.x - 1, m_pos.y - 1 };
		Point next2 = { m_pos.x - 1, m_pos.y };
		Point next3 = { m_pos.x - 1, m_pos.y + 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x < m_pos.x && danger.y == m_pos.y)
	{
		Point next1 = { m_pos.x + 1, m_pos.y - 1 };
		Point next2 = { m_pos.x + 1, m_pos.y };
		Point next3 = { m_pos.x + 1, m_pos.y + 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x == m_pos.x && danger.y > m_pos.y)
	{
		Point next1 = { m_pos.x - 1, m_pos.y - 1 };
		Point next2 = { m_pos.x, m_pos.y -1 };
		Point next3 = { m_pos.x + 1, m_pos.y - 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}
	else if (danger.x == m_pos.x && danger.y < m_pos.y)
	{
		Point next1 = { m_pos.x - 1, m_pos.y + 1 };
		Point next2 = { m_pos.x, m_pos.y + 1 };
		Point next3 = { m_pos.x + 1, m_pos.y + 1 };

		suggestedNexts.push_back(next1);
		suggestedNexts.push_back(next2);
		suggestedNexts.push_back(next3);
	}

	// only consider walkable tiles
	std::vector<Point> Walkable;
	for (auto& point : suggestedNexts)
	{
		if (map.IsWalkable(point.x, point.y))
		{
			Walkable.push_back(point);
		}
	}

	if (Walkable.empty())
	{
		return;
	}

	std::uniform_int_distribution<int> dist(0, (int)Walkable.size() - 1);
	int n = dist(rng);
	m_pos = Walkable[n];
}

// move randomly (along x/y axis)
void Agent::Idle(const MapManager& map)
{
	const int dx[4] = { 1, -1, 0, 0 };
	const int dy[4] = { 0, 0, 1, -1 };

	int i = rand() % 4;
	Point next{ m_pos.x + dx[i], m_pos.y + dy[i] };

	if (map.IsWalkable(next.x, next.y))
	{
		m_pos = next;
	}
}

void Agent::Explore(const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved)
{
	Point target = FindClosestUnvisited(map);

	if (target == m_pos)
	{
		Idle(map);
		return;
	}
	//using A* navigation
	StepToGoalAStar(target, map, agents, reserved);
}

void Agent::UpdateStateVariables()
{
	this->m_thirst += 3;
	this->m_hunger += 2;
	this->m_energy -= 1;
	
	this->m_thirst = std::max(0, std::min(100, this->m_thirst));
	this->m_energy = std::max(0, std::min(100, this->m_energy));
	this->m_hunger = std::max(0, std::min(100, this->m_hunger));
}

// reserve the tile to which the agent is about to move, if possible, to avoid steping on the same tiles
bool Agent::TryReserve(const MapManager& map, Point point, std::vector<int>& reserved)
{
	int key = point.y * map.GetWidth() + point.x;
	int current = reserved[key];
	if (current == -1) // no other gaent has reserved the wanted tile
	{
		reserved[key] = m_id; // reserve the tile
		return true;
	}

	// if the tile is already reserved
	if (this->m_id < current)
	{
		reserved[key] = m_id; // the agent with the lowest ID reserves it
		return true;
	}
	return false;
}

// if the agent can not move where inteded, pick an other adjjacent tile
bool Agent::PickSideStep(const MapManager& map, std::vector<int>& reserved, Point& to)
{
	const Point directions[4] = { {1,0},{-1,0},{0,1},{0,-1} };
	for (auto dir : directions)
	{
		Point point{ m_pos.x + dir.x, m_pos.y + dir.y };
		if (!map.IsWalkable(point.x, point.y)) continue;
		if (TryReserve(map, point, reserved))
		{
			// keep the first possible adjacent tile
			to = point;
			return true;
		}
	}
	return false;
}

void Agent::StepToGoalAStar(Point target, const MapManager& map, const std::vector<Agent>& agents, std::vector<int>& reserved)
{
	// check if target is changed
	bool targetIsLastGoal = false;
	if (target.x != m_lastGoal.x || target.y != m_lastGoal.y)
	{
		targetIsLastGoal = true;
	}
	// if there is no current path, the target has changed or the currect path is finnished -> calculate a new path
	if (m_path.empty() || targetIsLastGoal || m_pathIndex >= (int)m_path.size())
	{
		m_path = Pathfining::AStarPath(map, m_pos, target, m_id);

		if (m_path.size() <= 1)
		{
			m_pathIndex = 0;
			return;
		}

		m_pathIndex = 1;
		m_lastGoal = target;
	}

	if (m_pathIndex >= (int)m_path.size())
	{
		return;
	}

	// get the next tile
	Point next = m_path[m_pathIndex];

	// check if the next tile usable
	if (map.IsWalkable(next.x, next.y) && TryReserve(map, next, reserved))
	{
		int fromKey = m_pos.y * map.GetWidth() + m_pos.x;
		int toKey = next.y * map.GetWidth() + next.x;

		reserved[fromKey] = -1;
		reserved[toKey] = m_id;
		// move
		m_pos = next;
		m_pathIndex++;
		return;
	}
	
	// if the next tile can not be used take a side step
	Point alternativePOint;
	if (PickSideStep(map, reserved, alternativePOint))
	{
		int fromKey = m_pos.y * map.GetWidth() + m_pos.x;
		int toKey = alternativePOint.y * map.GetWidth() + alternativePOint.x;

		reserved[fromKey] = -1;
		reserved[toKey] = m_id;

		m_pos = alternativePOint;
		return;
	}
}

std::string Agent::GetActionString() const
{
	switch (this->m_action)
	{
	case Action::AVOID:
		return "AVOID";
	case Action::DRINK:
		return "DRINK";
	case Action::EAT:
		return "EAT";
	case Action::REST:
		return "REST";
	case Action::MOVE_TO_WATER:
		return "MOVE TO WATER";
	case Action::MOVE_TO_FOOD:
		return "MOVE TO FOOD";
	case Action::MOVE_TO_REST:
		return "MOVE TO REST";
	case Action::IDLE:
		return "IDLE";
	case Action::EXPLORE:
		return "EXPLORE";
	default: return "UNKNOWN_ACTION";
	}

}

void Agent::InitVisited(int w, int h)
{
	m_mapW = w;
	m_mapH = h;
	m_visited.assign(h * w, 0);
}

Point Agent::FindClosestUnvisited(const MapManager& map)
{
	// create queue
	std::queue<Point> queue;
	int w = map.GetWidth();
	int h = map.GetHeight();

	//m_seen tracks already processed tiles
	if((int)m_seen.size() != w*h)
	{
		m_seen.assign(w * h, 0);
	}

	//increase BFS stamp 
	m_seenstamp++;

	//start at agent pos
	queue.push(m_pos);

	int startID = m_pos.y * w + m_pos.x;

	// mark start as seen
	m_seen[startID] = m_seenstamp;

	const int dx[4]{ 1,-1,0,0 };
	const int dy[4]{ 0,0,1,-1 };

	// BFS loop
	while (!queue.empty())
	{
		Point point = queue.front();
		queue.pop();

		// if the next tile has not been visited it is returned
		if (!Isvisited(point.x, point.y, w))
		{
			return point;
		}
		//otherwise look at it's adjacent tiles
		for (int i = 0; i < 4; i++)
		{
			int nextx = point.x + dx[i];
			int nexty = point.y + dy[i];
			if (nextx < 0 || nexty < 0 || nextx >= w || nexty >= h) continue;
			
			int id = nexty * w + nextx;
			
			if (m_seen[id] == m_seenstamp) continue;

			if (!map.IsWalkable(nextx, nexty)) continue;

			m_seen[id] = m_seenstamp;
			
			queue.push({ nextx,nexty });
		}
	}
	return m_pos;
}

bool Agent::AllDiscovered(int totalTiles) const
{
	int c = 0;
	for (auto v : m_visited)
	{
		c += (v != 0);
	}
	return c >= totalTiles;
}

std::string Agent::GetCtrlSystemString() const
{
	switch (this->m_ctrlSystem)
	{
	case NPCControlSystem::FSM:
		return "FSM";
	case NPCControlSystem::UBC:
		return "UBC";
	default: return "UNKNOWN_CTRL";
	}
}
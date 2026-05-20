#include "Enemy.h"
#include <algorithm>
#include "MapManager.h"
#include "Agent.h"

void Enemy::Patrol(const MapManager& map, const std::vector<Agent>& agents, int step)
{
	// look for agents within adjacent tiles
	bool sawAgentThisStep = false;
	for (const Agent& agent : agents)
	{
		if (agent.GetPos() == Point{ m_pos.x + 1, m_pos.y } ||
			agent.GetPos() == Point{ m_pos.x - 1, m_pos.y } || 
			agent.GetPos() == Point{ m_pos.x, m_pos.y + 1 } || 
			agent.GetPos() == Point{ m_pos.x, m_pos.y - 1 } )
		{
			m_target = agent.GetPos();
			m_targetfound = true;
			sawAgentThisStep = true;
			break;
		}
	}
	
	// random movement
	if (!m_targetfound && step % 2 == 0)
	{
		const int dx[4] = { 1, -1, 0, 0 };
		const int dy[4] = { 0, 0, 1, -1 };

		int i = rand() % 4;
		m_target = { m_pos.x + dx[i], m_pos.y + dy[i] };
	}

	// move every other simulation step
	if(step % 2 == 0)
	{
		if (map.IsWalkable(m_target.x, m_target.y))
		{
			m_pos = m_target;
			m_targetfound = false;
		}
	}
}


#include "fsm.h"
#include"Constants.h"

Action decideFSM(const Agent& agent, Perception p, int totalTiles)
{
	if (p.enemyAdjacent)
	{
		return Action::AVOID;
	}
	if (p.thirst > T)
	{
		if (p.onWater)
		{
			return Action::DRINK;
		}
		else
		{
			return Action::MOVE_TO_WATER;
		}
	}
	if (p.hunger > H)
	{
		if(p.onFood)
		{
			return Action::EAT;
		}
		else
		{
			return Action::MOVE_TO_FOOD;
		}
	}
	if (p.energy < E)
	{
		if(p.onRest)
		{
			return Action::REST;
		}
		else
		{
			return Action::MOVE_TO_REST;
		}
	}
	if(agent.AllDiscovered(totalTiles))
	{
		return Action::IDLE;
	}

	return Action::EXPLORE;
}

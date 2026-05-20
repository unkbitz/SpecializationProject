#include "ubc.h"
#include "Constants.h"

Action decideUBC_FSMlike(const Agent& agent, Perception p, int totalTiles)
{
	// replicating the FSM behavior using step-like utility values
	float avoidUtility = 0.0f;
	if (p.enemyAdjacent)
	{
		avoidUtility = 1000.0f;
	}
	float drinkUtility = 0.0f;
	if (p.thirst > T)
	{
		drinkUtility = 3.0f;
	}
	float eatUtility = 0.0f;
	if(p.hunger > H)
	{
		eatUtility = 2.0f;
	}
	float restUtility = 0.0f;
	if (p.energy < E)
	{
		restUtility = 1.0f;
	}

	float exploreUtility = 0.5f;
	float idleUtility = 0.0f;

	if (agent.AllDiscovered(totalTiles))
	{
		idleUtility = 1.0f;
		exploreUtility = 0.0f;
	}

	// creating a vector of candidate "actions"
	std::vector<Candidate> cands;

	Candidate avoid = { Intent::AVOID, avoidUtility };
	Candidate drink = { Intent::DRINK, drinkUtility };
	Candidate eat = { Intent::EAT, eatUtility };
	Candidate rest = { Intent::REST, restUtility };
	Candidate idle = { Intent::IDLE, idleUtility };
	Candidate explore = { Intent::EXPLORE, exploreUtility };

	cands.push_back(avoid);
	cands.push_back(drink);
	cands.push_back(eat);
	cands.push_back(rest);
	cands.push_back(idle);
	cands.push_back(explore);

	// Finding the best candidate
	Intent best = SelectBestIntent(cands, (int)cands.size());
	//returning the actual ACTION
	return ResolveIntentToAction(best, p);
}

Action decideUBC(const Agent& agent, Perception p, int totalTiles)
{
	// Utility functions
	float avoidUtility = 0.0f;
	float drinkUtility = p.thirst * 0.2f;
	float eatUtility = p.hunger * 0.2f;
	float restUtility = (100 - p.energy) * 0.2f;
	float exploreUtility = (100 - p.hunger) * 0.15f + (100 - p.thirst) * 0.15f + p.energy * 0.2f;
	float idleUtility = 0.0f;

	if (agent.AllDiscovered(totalTiles))
	{
		idleUtility = 1.0f;
	}
	if (p.enemyAdjacent)
	{
		avoidUtility = 1000.0f;
	}

	// creating a vector of candidate "actions"
	std::vector<Candidate> cands;
	
	Candidate avoid = { Intent::AVOID, avoidUtility }; 
	Candidate drink = { Intent::DRINK, drinkUtility };
	Candidate eat = { Intent::EAT, eatUtility };
	Candidate rest = { Intent::REST, restUtility };
	Candidate idle = { Intent::IDLE, idleUtility };
	Candidate explore = { Intent::EXPLORE, exploreUtility };

	cands.push_back(avoid);
	cands.push_back(drink);
	cands.push_back(eat);
	cands.push_back(rest);
	cands.push_back(idle);
	cands.push_back(explore);

	// Finding the best candidate
	Intent best = SelectBestIntent(cands, (int)cands.size());
	// returning the actual ACTION
	return ResolveIntentToAction(best, p);
}

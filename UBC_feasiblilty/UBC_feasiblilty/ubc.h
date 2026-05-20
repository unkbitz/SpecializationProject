#pragma once
#include "Agent.h"

#include <vector>

Action decideUBC_FSMlike(const Agent& agent, Perception p, int totalTiles);
Action decideUBC(const Agent& agent, Perception p, int totalTiles);

struct Candidate
{
    Intent intent;
    float utility;
};

static int IntentPriority(Intent intent)
{
    switch (intent)
    {
    case Intent::AVOID:
    {
        return 6;
    }
    case Intent::DRINK:
    {
        return 5;
    }
    case Intent::EAT:
    {
        return 4;
    }
    case Intent::REST:
    {
        return 3;
    }
    case Intent::IDLE:
    {
        return 2;
    }
    case Intent::EXPLORE:
    {
        return 1;
    }
    default:
        return 0;
    }
}

static Intent SelectBestIntent(const std::vector<Candidate>& cands, int count)
{
    Intent best = cands[0].intent;
    float bestU = cands[0].utility;
    // looping though candidates and selecteing the best one
    for (int i = 1; i < count; ++i)
    {
        const float u = cands[i].utility;
        if (u > bestU)
        {
            bestU = u;
            best = cands[i].intent;
        }
        else if (u == bestU)
        {
            if (IntentPriority(cands[i].intent) > IntentPriority(best))
                best = cands[i].intent;
        }
    }
    return best;
}

// getting the actual ACTION based on the chosen intet (best candidate)
static Action ResolveIntentToAction(Intent intent, const Perception& p)
{
    switch (intent)
    {
    case Intent::AVOID:
    {
        return Action::AVOID;
    }
    case Intent::DRINK: 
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
    case Intent::EAT:
    {
        if (p.onFood)
        {
            return Action::EAT;
        }
        else
        {
            return Action::MOVE_TO_FOOD;
        }
    }
    case Intent::REST:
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
    case Intent::IDLE:
    {
        return Action::IDLE;
    }
    case Intent::EXPLORE:
    {
        return Action::EXPLORE;
    }
    default:
    {
        return Action::EXPLORE;
    }
    }
}
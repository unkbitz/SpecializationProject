#pragma once

#ifndef GAME
#define GAME

#include "Play.h"
#include "Pathfinding.h"
#include "Constants.h"
#include "Agent.h"
#include "Enemy.h"
#include <unordered_map>
#include <random>

extern MapManager* map;
extern bool gameStarted;
extern int delay;
extern std::chrono::milliseconds duration;

// initialises one experiment run
bool StartGame();
//finalizes a run, computes statistics and starts next run if any remain
void FinishAndStartNextRun();
// executes one simulation step:
// enemy movement, perception, decision-making, action execution, state updates, and death handling
void DoOneSimulationStep();
//Main updtae loop
void Update();
void Draw();
void Exit();

void ExecuteAction(Agent& a, Action action, std::vector<int>& reserved);
// Builds the agent perception used by the decision system
Perception Sense(Agent& agent);

int FindAgentAtTile(Point tile);
int FindAgentIndexById(int id);
void DrawInfo();
float ComputeExploredPercent(const Agent& agent);
static const char* ModeToString(Mode m);

#endif
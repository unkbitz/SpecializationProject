#pragma once
#include <cstdint>
#include <string>

struct RunStats
{
	int runID = 0;
	uint32_t seed = 0;
	std::string systemLabel;
	int StepsEnd = 0;

	int agentsStart = 0;
	int agentsAliveEnd = 0;
	int deaths = 0;

	float decisionTimeNs = 0.0f;
	float decisionCountUBC = 0.0f;
	float decisionCountFSM = 0.0f;

	int deathStepSum = 0;

	float agree = 0.0f;

	int actDrink = 0;
	int actEat = 0;
	int actRest = 0;
	int actAvoid = 0;
	int actExplore = 0;

	int actMoveToWater = 0;
	int actMoveToFood = 0;
	int actMoveToRest = 0;
	int actIdle = 0;

	float exploredAverage = 0.0f;
};

extern RunStats stats;

struct Point
{
	int x, y;
	Point() : x(0), y(0) {}
	Point(int _x, int _y) : x(_x), y(_y) {}

	// Overload == operator
	bool operator==(const Point& other) const
	{
		return x == other.x && y == other.y;
	}
};

enum class Mode
{
	SURVIVAL,
	AGREEMENT,
	EXPLORATION
};

enum class Action
{
	AVOID,
	DRINK,
	EAT,
	REST,
	MOVE_TO_WATER,
	MOVE_TO_FOOD,
	MOVE_TO_REST,
	IDLE,
	EXPLORE
};

enum class Intent
{
	AVOID,
	DRINK,
	EAT,
	REST,
	EXPLORE,
	IDLE
};

struct Perception
{
	int thirst = 50;
	int hunger = 80;
	int energy = 40;
	bool onWater;
	bool onFood;
	bool onRest;
	bool enemyAdjacent = false;
};

enum class NPCControlSystem
{
	FSM,
	UBC
};
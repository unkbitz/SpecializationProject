#define PLAY_IMPLEMENTATION
#define PLAY_USING_GAMEOBJECT_MANAGER
#include "Game.h"
#include "fsm.h"
#include "ubc.h"

#include <psapi.h>
#pragma comment(lib, "psapi.lib")

#include <windows.h>
#include <fstream>
#include <chrono>

bool gameStarted = false;
MapManager* map = nullptr;
std::vector<Agent> agents;
std::vector<Enemy> enemies;
int selectedA_ID = -1;
int selectedB_ID = -1;
int selectedA_INDEX = -1;
int selectedB_INDEX = -1;

int FSMAgents = 10;
int UBCAgents = 10;
int AmountOfEnemies = 1;
int totalTiles = 0;
int totaltWalkableTiles = 0;
int step = 0;
std::ofstream logRuns;
static auto last = std::chrono::steady_clock::now();
static double acc = 0.0;
int meaningOfLife = 42;
static bool runsLogOpened = false;

static std::vector<int> reserved;

float meanSurvivalTime = 0.0f;

bool simFinnished = false;
std::chrono::high_resolution_clock::time_point t0;
int agree = 0;
// comparisonCount: how many times the FSM decision is compared to UBC
int comparisonCount = 0;

uint64_t fsmDecisionTimeNs = 0;
uint64_t ubcDecisionTimeNs = 0;
uint64_t ubc_fsmlike_DecisionTimeNs = 0;
uint64_t decisionCountFSM = 0;
uint64_t decisionCountUBC = 0;
uint64_t decisionCountUBC_FSMlike = 0;

Mode mode = Mode::EXPLORATION;
bool agreementRun = false;
bool explorationRun = false;
bool survivalRun = false;

RunStats stats;
static int runCounter = 0;
static size_t GetPeakWorkingSetBytes()
{
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
    {
        return (size_t)pmc.PeakWorkingSetSize;
    }
    return 0;
}

bool StartGame()
{

    if (!runsLogOpened)
    {
        logRuns.open("runs.csv", std::ios::out | std::ios::trunc);
        logRuns << "runID,seed,mode,systemLabel,"
            << "fsmAgents,ubcAgents,enemies,"
            << "stepsEnd,agentsStart,agentsAliveEnd,deaths,meanDeathStep,"
            << "agree,agreementRate,"
            << "meanFSM_ns,meanUBC_ns,meanUBC_FSMlike_ns,peakWS_MB,runtime_ms,"
            << "actDrink,actEat,actRest,actAvoid,actExplore,actMoveToWater,actMoveToFood,actMoveToRest,actIdle,"
            << "exploredAverage"
            << "\n";
        runsLogOpened = true;
    }

    stats = RunStats{};
    stats.runID = runCounter++;
    step = 0;
    simFinnished = false;
    agree = 0;
    comparisonCount = 0;
    fsmDecisionTimeNs = 0;
    ubcDecisionTimeNs = 0;
    decisionCountUBC = 0;
    decisionCountFSM = 0;
    ubc_fsmlike_DecisionTimeNs = 0;
    decisionCountUBC_FSMlike = 0;
    meanSurvivalTime = 0.0f;
    stats.seed = meaningOfLife + stats.runID;
    srand(stats.seed);

    agreementRun = false;
    explorationRun = false;
    survivalRun = false;

    acc = 0.0;
    last = std::chrono::steady_clock::now();

    enemies.clear();
    agents.clear();

    //r is runcounter before it's increased
    int r = stats.runID;
    std::cout << r << std::endl;
    if (r < 1)
    {
        mode = Mode::SURVIVAL;
        FSMAgents = 10;
        UBCAgents = 10;
    }
    else if (r < 11)
    {
        mode = Mode::EXPLORATION;
        FSMAgents = 20;
        UBCAgents = 0;
    }
    else if (r < 21)
    {
        mode = Mode::EXPLORATION;
        FSMAgents = 0;
        UBCAgents = 20;
    }
    else if (r < 31)
    {
        mode = Mode::EXPLORATION;
        FSMAgents = 10;
        UBCAgents = 10;
    }

    else if (r < 41)
    {
        mode = Mode::SURVIVAL;
        FSMAgents = 20;
        UBCAgents = 0;
    }
    else if (r < 51)
    {
        mode = Mode::SURVIVAL;
        FSMAgents = 0;
        UBCAgents = 20;
    }
    else if (r < 61)
    {
        mode = Mode::SURVIVAL;
        FSMAgents = 10;
        UBCAgents = 10;
    }
    else if (r < 71)
    {
        mode = Mode::AGREEMENT;
        FSMAgents = 20;
        UBCAgents = 0;
    }
    else
    {
        std::cout << "Testing done" << std::endl;
        return false;
    }

    std::string mapFile = "";
    if (FSMAgents + UBCAgents == 2)
    {
        mapFile = "Map2v2.txt";
    }
    else
    {
        mapFile = "MapWalls.txt";
    }

    delete map;
    map = nullptr;
    map = new MapManager(mapFile);
    if (!map->LoadMap())
    {
        delete map;
        map = nullptr;
        return false;
    }

    int e = 0;
    const auto& agentStarts = map->GetAgentStartPos();
    const auto& enemyStarts = map->GetEnemyStartPos();

    bool SelectedUBCAssigned = false;
    bool SelectedFSMAssigned = false;

    rng.seed(stats.seed);
    auto shuffledStarts = agentStarts;
    std::shuffle(shuffledStarts.begin(), shuffledStarts.end(), rng);

    for (int i = 0; i < FSMAgents; ++i)
    {
        if (agentStarts.empty())
        {
            break;
        }

        agents.emplace_back(NPCControlSystem::FSM, shuffledStarts[i]);
        if (!SelectedFSMAssigned)
        {
            selectedB_INDEX = i;
            selectedB_ID = selectedB_INDEX;
            SelectedFSMAssigned = true;
        }
    }

    for (int i = 0; i < UBCAgents; ++i)
    {
        if (agentStarts.empty())
        {
            break;
        }
        agents.emplace_back(NPCControlSystem::UBC, shuffledStarts[FSMAgents + i]);
        if (!SelectedUBCAssigned)
        {
            selectedA_INDEX = FSMAgents + i;
            selectedA_ID = selectedA_INDEX;
            SelectedUBCAssigned = true;
        }

    }

    for (int i = 0; i < agents.size(); ++i)
    {
        agents[i].SetID(i);
        agents[i].InitVisited(map->GetWidth(), map->GetHeight());
        agents[i].MarkVisited(agents[i].GetPos().x, agents[i].GetPos().y, map->GetWidth());
    }

    stats.agentsStart = agents.size();
    if (mode == Mode::SURVIVAL)
    {
        survivalRun = true;
        for (int i = 0; i < AmountOfEnemies; ++i)
        {
            enemies.emplace_back(enemyStarts[e]);
            e = (e + 1) % enemyStarts.size();
        }
    }
    else if (mode == Mode::AGREEMENT)
    {
        agreementRun = true;
        std::cout << "AGREEMENT RUN!" << std::endl;
    }
    else if (mode == Mode::EXPLORATION)
    {
        explorationRun = true;
        std::cout << "EXPLORATION RUN!" << std::endl;
    }

    if (UBCAgents > 0 && FSMAgents > 0)
    {
        stats.systemLabel = "mixed";
    }
    else if (UBCAgents > 0)
    {
        stats.systemLabel = "UBC";
    }
    else if (FSMAgents > 0)
    {
        stats.systemLabel = "FSM";
    }

    totalTiles = map->GetWidth() * map->GetHeight();
    totaltWalkableTiles = map->CountWalkables();
    t0 = std::chrono::high_resolution_clock::now();
    return true;
}

void FinishAndStartNextRun()
{
    if (!simFinnished)
    {
        std::cout << "Run " << stats.runID << " finished" << std::endl;

        auto t1 = std::chrono::high_resolution_clock::now();
        auto runtime_ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

        size_t peakMemBytes = GetPeakWorkingSetBytes();
        double peakMemMB = peakMemBytes / (1024.0 * 1024.0);

        double agreementRate = -1;
        if (agreementRun)
        {
            if (comparisonCount > 0)
            {
                agreementRate = (double)agree / comparisonCount;
            }
            else
            {
                agreementRate = 0.0;
            }
        }
        double meanFSM_ns = 0;
        double meanUBC_ns = 0;
        double meanUBC_FSMlike_ns = 0;
        if (decisionCountFSM > 0)
        {
            meanFSM_ns = double(fsmDecisionTimeNs) / decisionCountFSM;
        }
        if (agreementRun)
        {
            meanUBC_ns = -1;
        }
        else
        {
            if (decisionCountUBC > 0)
            {
                meanUBC_ns = double(ubcDecisionTimeNs) / decisionCountUBC;
            }
        }
        if (decisionCountUBC_FSMlike > 0)
        {
            meanUBC_FSMlike_ns = double(ubc_fsmlike_DecisionTimeNs) / decisionCountUBC_FSMlike;
        }

        if (stats.deaths > 0)
        {
            meanSurvivalTime = (float)stats.deathStepSum / stats.deaths;
        }

        stats.agentsAliveEnd = (int)agents.size();
        stats.agree = (float)agree;
        stats.decisionCountFSM = (float)decisionCountFSM;
        stats.decisionCountUBC = (float)decisionCountUBC;
        stats.StepsEnd = step;
        stats.decisionTimeNs = (float)(fsmDecisionTimeNs + ubcDecisionTimeNs + ubc_fsmlike_DecisionTimeNs);
        
        if (explorationRun)
        {
            float sum = 0.0f;
            for (auto& agent : agents)
            {
                sum += ComputeExploredPercent(agent);
            }
            if (agents.empty())
            {
                stats.exploredAverage = 0.0f;
            }
            else
            {
                stats.exploredAverage = sum / (float)agents.size();
            }
        }
        logRuns
            << stats.runID << ","
            << stats.seed << ","
            << ModeToString(mode) << ","
            << stats.systemLabel << ","
            << FSMAgents << ","
            << UBCAgents << ","
            << (mode == Mode::SURVIVAL ? AmountOfEnemies : 0) << ","
            << stats.StepsEnd << ","
            << stats.agentsStart << ","
            << stats.agentsAliveEnd << ","
            << stats.deaths << ","
            << meanSurvivalTime << ","
            << agree << ","
            << agreementRate << ","
            << meanFSM_ns << ","
            << meanUBC_ns << ","
            << meanUBC_FSMlike_ns << ","
            << peakMemMB << ","
            << runtime_ms << ","
            << stats.actDrink << ","
            << stats.actEat << ","
            << stats.actRest << ","
            << stats.actAvoid << ","
            << stats.actExplore << ","
            << stats.actMoveToWater << ","
            << stats.actMoveToFood << ","
            << stats.actMoveToRest << ","
            << stats.actIdle << ","
            << stats.exploredAverage
            << "\n";

        logRuns.flush();
        simFinnished = true;

        if (runCounter < MAX_RUNS)
        {
            std::cout << "Starting next run...\n";
            StartGame();
        }
        else
        {
            std::cout << "All runs finished\n";
        }
    }
    return; // simulation finished
}

void DoOneSimulationStep()
{
    // reserving tiles to aoid agents waiting on each other
    int w = map->GetWidth();
    int h = map->GetHeight();
    int n = w * h;

    if ((int)reserved.size() != n)
    {
        reserved.assign(n, -1);
    }
    else
    {
        std::fill(reserved.begin(), reserved.end(), -1);
    }

    auto tileIdx = [w](Point p) { return p.y * w + p.x; };

    for (const auto& agent : agents)
    {
        reserved[tileIdx(agent.GetPos())] = agent.GetID();
    }
    for (Enemy& enemy : enemies)
    {
        enemy.Patrol(*map, agents, step);
    }
    for (Agent& a : agents)
    {
        Perception perception = Sense(a);
        Action f = Action::EXPLORE;
        Action u = Action::EXPLORE;
        if (agreementRun)
        {
            if (a.GetCtrlSystem() == NPCControlSystem::FSM)
            {
                auto timeFSM0 = std::chrono::high_resolution_clock::now();
                f = decideFSM(a, perception, totalTiles);
                auto timeFSM1 = std::chrono::high_resolution_clock::now();
                fsmDecisionTimeNs += std::chrono::duration_cast<std::chrono::nanoseconds>(timeFSM1 - timeFSM0).count();

                // u is done on the FSM-agents state to validate agreement
                auto timeUBC_FSMlike0 = std::chrono::high_resolution_clock::now();
                u = decideUBC_FSMlike(a, perception, totalTiles);
                auto timeUBC_FSMlike1 = std::chrono::high_resolution_clock::now();
                ubc_fsmlike_DecisionTimeNs += std::chrono::duration_cast<std::chrono::nanoseconds>(timeUBC_FSMlike1 - timeUBC_FSMlike0).count();

                decisionCountFSM++;
                decisionCountUBC_FSMlike++;
            }
            else if (a.GetCtrlSystem() == NPCControlSystem::UBC)
            {
                u = decideUBC_FSMlike(a, perception, totalTiles);
                decisionCountUBC++;
            }
        }
        else
        {
            if (a.GetCtrlSystem() == NPCControlSystem::FSM)
            {
                auto timeFSM0 = std::chrono::high_resolution_clock::now();
                f = decideFSM(a, perception, totalTiles);
                auto timeFSM1 = std::chrono::high_resolution_clock::now();
                fsmDecisionTimeNs += std::chrono::duration_cast<std::chrono::nanoseconds>(timeFSM1 - timeFSM0).count();
                decisionCountFSM++;
            }
            else if (a.GetCtrlSystem() == NPCControlSystem::UBC)
            {
                auto timeUBC_FSMlike0 = std::chrono::high_resolution_clock::now();
                u = decideUBC(a, perception, totalTiles);
                auto timeUBC_FSMlike1 = std::chrono::high_resolution_clock::now();
                ubcDecisionTimeNs += std::chrono::duration_cast<std::chrono::nanoseconds>(timeUBC_FSMlike1 - timeUBC_FSMlike0).count();
                decisionCountUBC++;
            }
        }
        bool updateTick = false;
        if (step > 0 && step % 2 == 0)
        {
            updateTick = true;
        }
        switch (a.GetCtrlSystem())
        {
        case NPCControlSystem::FSM:
        {
            a.SetAction(f);
            ExecuteAction(a, a.GetAction(), reserved);
            a.MarkVisited(a.GetPos().x, a.GetPos().y, map->GetWidth());
            if(updateTick)
            {
                a.UpdateStateVariables();
            }
            if (agreementRun)
            {
                comparisonCount++;
                if (f == u)
                {
                    agree++;
                }
            }
            break;
        }
        case NPCControlSystem::UBC:
        {
            a.SetAction(u);
            ExecuteAction(a, a.GetAction(), reserved);
            a.MarkVisited(a.GetPos().x, a.GetPos().y, map->GetWidth());
            if(updateTick)
            {
                a.UpdateStateVariables();
            }
            break;
        }
        }
    }
    std::vector<int> deadAgents;
    for (int i = 0; i < (int)agents.size(); ++i)
    {
        for (const Enemy& e : enemies)
        {
            if (agents[i].GetPos() == e.GetPos())
            {
                deadAgents.push_back(i);
                break;
            }
        }
    }
    // removing agents from the back
    std::sort(deadAgents.begin(), deadAgents.end());
    bool stepLogged = false;
    for (int k = (int)deadAgents.size() - 1; k >= 0; --k)
    {
        if(!headless)
        {
            if (!stepLogged)
            {
                std::cout << "step: " << step << std::endl;
                stepLogged = true;
            }
            std::cout << "Agent " << agents[deadAgents[k]].GetID() << " died!" << std::endl;
        }
        stats.deaths++;
        stats.deathStepSum += step;
        agents.erase(agents.begin() + deadAgents[k]);
    }
}

void Update()
{
    if (!map) return;
    if (headless)
    {
        const int stepsPerUpdate = 2000;

        for (int i = 0; i < stepsPerUpdate && step < MAX_STEPS; ++i)
        {
            DoOneSimulationStep();
            step++;

            if (step % 1000 == 0)
            {
                auto now = std::chrono::high_resolution_clock::now();
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - t0).count();

                std::cout << "step: " << step
                    << "  elapsed(ms): " << elapsed
                    << "  steps/s: " << (step * 1000.0 / elapsed)
                    << std::endl;
            }
        }

        if (step >= MAX_STEPS)
        {
            FinishAndStartNextRun();
        }
        return;
    }

    const double simStep = 0.2; // seconds

    int maxSubSteps = 1;

    int sub = 0;

    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<double> dt = now - last;
    last = now;

    double frameDt = dt.count();
    if (frameDt > 0.25) frameDt = 0.25;
    acc += frameDt;
    while (acc >= simStep && sub < maxSubSteps)
    {
        acc -= simStep;
        DoOneSimulationStep();
        step++;
        sub++;
    }
}

void Draw()
{
    if (!map) return;

    MouseData* mouseData = PlayInput::Instance().GetMouseData();

    static bool prevLeft = false;
    static bool prevRight = false;

    bool leftPressed = mouseData->left && !prevLeft;
    bool rightPressed = mouseData->right && !prevRight;

    prevLeft = mouseData->left;
    prevRight = mouseData->right;

    Point tile = map->GetTileFromMouse(mouseData->pos.x, mouseData->pos.y);

    if (tile.x != -1 && tile.y != -1)
    {
        if (leftPressed)
        {
            selectedA_ID = FindAgentAtTile(tile);
        }

        if (rightPressed)
        {
            selectedB_ID = FindAgentAtTile(tile);
        }
    }
    if (selectedB_ID != -1)
    {
        selectedB_INDEX = FindAgentIndexById(selectedB_ID);
        if (selectedB_INDEX == -1)
        {
            selectedB_ID = -1;
            selectedB_INDEX = -1;
        }
    }
    else
    {
        selectedB_INDEX = -1;
    }
    if (selectedA_ID != -1)
    {
        selectedA_INDEX = FindAgentIndexById(selectedA_ID);
        if (selectedA_INDEX != -1)
        {
            const std::vector<uint8_t>* fog = nullptr;
            fog = &agents[selectedA_INDEX].GetVisited();
            map->RenderMap(fog);
        }
        else
        {
            selectedA_ID = -1;
            selectedA_INDEX = -1;
            map->RenderMap();
        }
    }
    else
    {
        selectedA_INDEX = -1;
        map->RenderMap();
    }

    Vector2f topLeft{ tile.x * TILE_SIZE, tile.y * TILE_SIZE };
    Play::DrawRect(topLeft, { topLeft.x + TILE_SIZE, topLeft.y + TILE_SIZE }, Play::cGreen, false);

    for (Agent& a : agents)
    {
        map->RenderAgent(a.GetPos(), a.GetCtrlSystem());
    }

    for (Enemy& e : enemies)
    {
        map->RenderEnemy(e.GetPos());
    }

    DrawInfo();

}

void Exit()
{
    if (map) delete map;
}

void ExecuteAction(Agent& agent, Action action, std::vector<int>& reserved)
{
    switch (action)
    {
    case Action::AVOID:
        stats.actAvoid++;
        agent.Avoid(*map);
        break;
    case Action::DRINK:
        stats.actDrink++;
        agent.Drink();
        break;
    case Action::EAT:
        stats.actEat++;
        agent.Eat();
        break;
    case Action::REST:
        stats.actRest++;
        agent.Rest();
        break;
    case Action::MOVE_TO_WATER:
        stats.actMoveToWater++;
        agent.MoveToWater(*map, agents, reserved);
        break;
    case Action::MOVE_TO_FOOD:
        stats.actMoveToFood++;
        agent.MoveToFood(*map, agents, reserved);
        break;
    case Action::MOVE_TO_REST:
        stats.actMoveToRest++;
        agent.MoveToRest(*map, agents, reserved);
        break;
    case Action::IDLE:
        stats.actIdle++;
        agent.Idle(*map);
        break;
    case Action::EXPLORE:
        stats.actExplore++;
        agent.Explore(*map, agents, reserved);
        break;
    }
}

Perception Sense(Agent& agent)
{
    Perception p;
    p.enemyAdjacent = false;
    for (const Enemy& enemy : enemies)
    {
        Point enemyPos = enemy.GetPos();
        Point agentPos = agent.GetPos();
        if ((abs(enemyPos.x - agentPos.x) + abs(enemyPos.y - agentPos.y)) == 1)
        {
            p.enemyAdjacent = true;
            agent.SetEnemyPos(enemyPos);
            break;
        }
    }
    p.thirst = agent.GetThirst();
    p.hunger = agent.GetHunger();
    p.energy = agent.GetEnergy();
    p.onWater = (map->GetTile(agent.GetPos().x, agent.GetPos().y) == 'W');
    p.onFood = (map->GetTile(agent.GetPos().x, agent.GetPos().y) == 'F');
    p.onRest = (map->GetTile(agent.GetPos().x, agent.GetPos().y) == 'R');
    return p;
}

int FindAgentIndexById(int id)
{
    for (int i = 0; i < (int)agents.size(); ++i)
    {
        if (agents[i].GetID() == id)
        {
            return i;
        }
    }
    return -1;
}

int FindAgentAtTile(Point tile)
{
    for (int i = 0; i < agents.size(); ++i)
    {
        if (agents[i].GetPos() == tile)
        {
            return agents[i].GetID();
        }
    }
    return -1;
}

void DrawInfo()
{
    if (selectedA_INDEX == -1)
    {
        Play::DrawDebugText({ DISPLAY_WIDTH / 2, 8 }, "A: Left click an agent to display info here", Play::cWhite);
    }
    else
    {
        Play::Colour color = Play::cWhite;
        if (agents[selectedA_INDEX].GetCtrlSystem() == NPCControlSystem::FSM)
        {
            color = Play::cMagenta;
        }
        else if (agents[selectedA_INDEX].GetCtrlSystem() == NPCControlSystem::UBC)
        {
            color = Play::cCyan;
        }
        std::string Aprint =
            "A ID: " + std::to_string(agents[selectedA_INDEX].GetID()) +
            " " + agents[selectedA_INDEX].GetCtrlSystemString() +
            " T: " + std::to_string(agents[selectedA_INDEX].GetThirst()) +
            " H: " + std::to_string(agents[selectedA_INDEX].GetHunger()) +
            " E: " + std::to_string(agents[selectedA_INDEX].GetEnergy()) +
            " Action: " + agents[selectedA_INDEX].GetActionString();


        Play::DrawDebugText({ DISPLAY_WIDTH / 2, 8 }, Aprint.c_str(), color);
        auto p = agents[selectedA_INDEX].GetPos();
        int px = p.x * TILE_SIZE + TILE_SIZE / 2;
        int py = p.y * TILE_SIZE + TILE_SIZE / 2;
        Play::DrawDebugText({ px, py }, "A", Play::cBlack);
    }
    if (selectedB_INDEX == -1)
    {
        Play::DrawDebugText({ DISPLAY_WIDTH / 2,  DISPLAY_HEIGHT - 8 }, "B: Right click an agent to display info here", Play::cWhite);
    }
    else
    {
        Play::Colour color = Play::cWhite;
        if (agents[selectedB_INDEX].GetCtrlSystem() == NPCControlSystem::FSM)
        {
            color = Play::cMagenta;
        }
        else if (agents[selectedB_INDEX].GetCtrlSystem() == NPCControlSystem::UBC)
        {
            color = Play::cCyan;
        }

        std::string Bprint =
            "B ID: " + std::to_string(agents[selectedB_INDEX].GetID()) +
            " " + agents[selectedB_INDEX].GetCtrlSystemString() +
            " T: " + std::to_string(agents[selectedB_INDEX].GetThirst()) +
            " H: " + std::to_string(agents[selectedB_INDEX].GetHunger()) +
            " E: " + std::to_string(agents[selectedB_INDEX].GetEnergy()) +
            " Action: " + agents[selectedB_INDEX].GetActionString();

        Play::DrawDebugText({ DISPLAY_WIDTH / 2,  DISPLAY_HEIGHT - 8 }, Bprint.c_str(), color);
        auto p = agents[selectedB_INDEX].GetPos();
        int px = p.x * TILE_SIZE + TILE_SIZE / 2;
        int py = p.y * TILE_SIZE + TILE_SIZE / 2;
        Play::DrawDebugText({ px, py }, "B", Play::cBlack);
    }
}

float ComputeExploredPercent(const Agent& agent)
{
    if (totaltWalkableTiles <= 0) return 0.0f;
    int countVisited = agent.GetVisitedCount();
    return (float)countVisited / (float)totaltWalkableTiles;

}

static const char* ModeToString(Mode m)
{
    switch (m)
    {
    case Mode::SURVIVAL:
    {
        return "SURVIVAL";
    }
    case Mode::AGREEMENT:
    {
        return "AGREEMENT";
    }
    case Mode::EXPLORATION:
    {
        return "EXPLORATION";
    }
    default:
    {
        return "UNKNOWN";
    }
    }
}
// UBC_feasiblilty.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "fsm.h"
#include "ubc.h"

int main()
{
    int FSMhunger = 80;
    int FSMenergy = 40;
    int UBChunger = 80;
    int UBCenergy = 40;
    for (int tick = 0; tick < 100; ++tick)
    {
        std::cout << "Tick: " << tick << std::endl;
        std::cout << "FSM: Hunger: " << FSMhunger << " Energy: " << FSMenergy << std::endl;
        std::cout << "UBC: Hunger: " << UBChunger << " Energy: " << UBCenergy << std::endl;

        Action FSMaction = decideFSM(FSMhunger, FSMenergy);
        const char* currentFSMAction = "Unknown";
        if(FSMaction == Action::EAT)
        {
            currentFSMAction = "Eat";
        }
        else if (FSMaction == Action::REST)
        {
            currentFSMAction = "Rest";
        }
        else if (FSMaction == Action::IDLE)
        {
            currentFSMAction = "Idle";
        }

        Action UBCaction = decideUBC(UBChunger, UBCenergy);
        const char* currentUBCAction = "Unknown";
        if (UBCaction == Action::EAT)
        {
            currentUBCAction = "Eat";
        }
        else if (UBCaction == Action::REST)
        {
            currentUBCAction = "Rest";
        }
        else if (UBCaction == Action::IDLE)
        {
            currentUBCAction = "Idle";
        }

        std::cout << "Current FSM Action: " << currentFSMAction << std::endl;
        std::cout << "Current UBC Action: " << currentUBCAction << std::endl << std::endl;
        
        if (FSMaction == Action::EAT)
        {
            FSMhunger -= 15;
        }
        else if (FSMaction == Action::REST)
        {
            FSMenergy += 10;
        }
        FSMhunger += 5;
        FSMenergy -= 2;

        if (UBCaction == Action::EAT)
        {
            UBChunger -= 15;
        }
        else if (UBCaction == Action::REST)
        {
            UBCenergy += 10;
        }
        UBChunger += 5;
        UBCenergy -= 2;

        FSMhunger = std::max(0, std::min(100, FSMhunger));
        FSMenergy = std::max(0, std::min(100, FSMenergy));
        UBChunger = std::max(0, std::min(100, UBChunger));
        UBCenergy = std::max(0, std::min(100, UBCenergy));
    }
    return 0;
}

#pragma once
#include <windows.h>
#include <iostream>

void EnableConsole()
{
    AllocConsole(); // Allocate a new console
    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout); // Redirect stdout to the console
    std::cout << "Console enabled!\n";
}

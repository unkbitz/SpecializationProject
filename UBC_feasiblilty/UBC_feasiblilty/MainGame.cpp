#include "Game.h"
#include "EnableConsole.h"

// The entry point for a PlayBuffer program
void MainGameEntry(PLAY_IGNORE_COMMAND_LINE)
{
	EnableConsole();
	Play::CreateManager(DISPLAY_WIDTH, DISPLAY_HEIGHT, DISPLAY_SCALE);
	if (!gameStarted)
	{
		gameStarted = StartGame();
	}
}

// Called by PlayBuffer every frame (60 times a second!)
bool MainGameUpdate(float elapsedTime)
{
	Play::ClearDrawingBuffer(Play::cBlack);

	if (!gameStarted)
	{
		Play::DrawDebugText({ 20, 20 }, "Failed to load Map.txt", Play::cRed);
		Play::PresentDrawingBuffer();
		return Play::KeyDown(VK_ESCAPE);
	}

	//Update and Draw
	Update();
	if(!headless)
	{
		Draw();
	}

	Play::PresentDrawingBuffer();
	return Play::KeyDown(VK_ESCAPE);
}

// Gets called once when the player quits the game 
int MainGameExit(void)
{
	Exit();
	Play::DestroyManager();
	return PLAY_OK;
}

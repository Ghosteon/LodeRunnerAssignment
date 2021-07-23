/***************************************************************************
	   	   Simple Lode Runner		[16.07.21 - 23.07.21]

Controls
  - Left/Right buttons - move left or right
  - Up/Down buttons - use ladders
  - Mouse LeftButton - dig a hole right/left depending on player's direction

Window size is possible to set from the command-line, e.g.:
  - load_runner_win32 -window 800x600 

***************************************************************************/

#include "Core/GameObject.h"
#include "Utility/LaunchOptionsParser.h"

int main(int argc, char *argv[])
{
	int width = 480;
	int height = 310;
	LaunchOptionsParser launch_options(argc, argv);
	GetCustomWindowSize(launch_options, width, height);
	return run(new GameObject(width, height, "Lode Runner"));
}


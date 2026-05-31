#include <iostream>
#include <gameOfLife.h>

int main()
{
	GameOfLife gol = GameOfLife(
		{0, 1,
		 1, 2,
		 2, 0,
		 2, 1,
		 2, 2,
		 -2000000000000, -2000000000000,
		 -2000000000001, -2000000000001,
		 -2000000000000, -2000000000001});

	gol.printToConsole();
	for (size_t i = 0; i < 10; i++)
	{
		gol.advanceGeneration();
		gol.printToConsole();
	}

	return 0;
}
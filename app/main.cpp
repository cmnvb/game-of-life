#include <iostream>
#include <fstream>
#include <gameOfLife.h>

int main()
{
	GameOfLife gol = GameOfLife();

	std::ifstream input("../sampleInput.life");
	if (!input.is_open())
	{
		std::cerr << "Could't open file! Likely missing!";
		return 1;
	}

	std::string firstLine;
	std::vector<Cell> cells{};
	std::getline(input, firstLine);
	if (firstLine != "#Life 1.06")
	{
		std::cerr << "File format not in Life 1.06!";
		return 1;
	}

	int64_t x, y;
	while (input >> x >> y)
	{
		gol.insertCell(Cell(x, y));
	}

	for (size_t i = 0; i < 10; i++)
	{
		gol.advanceGeneration();
	}

	gol.printToConsole();
	gol.printToFile("result.life");
	return 0;
}
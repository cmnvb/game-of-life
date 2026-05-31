#include "gameOfLife.h"
#include <unordered_map>
#include <fstream>
#include <iostream>
#include <string>

void GameOfLife::insertCell(const Cell &cell)
{
	currentGeneration.insert(cell);
}

void GameOfLife::printToConsole()
{
	std::cout << "#Life 1.06" << std::endl;
	for (auto &cell : currentGeneration)
	{
		std::cout << cell.x << " " << cell.y << std::endl;
	}

	std::cout << std::endl;
}

void GameOfLife::printToFile(std::string fileName)
{
	std::ofstream result(fileName);
	result << "#Life 1.06";
	for (auto &cell : currentGeneration)
	{
		result << std::endl
			   << cell.x << " " << cell.y;
	}
}

void GameOfLife::advanceGeneration()
{
	for (const auto &cell : currentGeneration)
	{
		for (int xMod = -1; xMod <= 1; xMod++)
		{
			for (int yMod = -1; yMod <= 1; yMod++)
			{
				if (xMod == 0 && yMod == 0)
				{
					continue;
				}

				if (cell.x == MIN && xMod == -1 || cell.x == MAX && xMod == 1)
				{
					continue;
				}

				if (cell.y == MIN && yMod == -1 || cell.y == MAX && yMod == 1)
				{
					continue;
				}

				potentialCells[Cell(cell.x + xMod, cell.y + yMod)]++;
			}
		}
	}

	for (auto &[cell, neighbourCount] : potentialCells)
	{
		if (neighbourCount == 3 || (checkCellExists(cell) && neighbourCount == 2))
		{
			nextGeneration.insert(cell);
		}
	}

	currentGeneration = std::move(nextGeneration);
	nextGeneration.clear();
	potentialCells.clear();
}

int GameOfLife::checkCellExists(const Cell &cell)
{
	return currentGeneration.find(cell) != currentGeneration.end();
}
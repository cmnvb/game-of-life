#include "gameOfLife.h"
#include <iostream>
#include <unordered_map>

GameOfLife::GameOfLife(const std::vector<int64_t> &posNumbers)
{
	for (size_t i = 0; i < posNumbers.size(); i += 2)
	{
		currentGeneration.insert(Cell(posNumbers[i], posNumbers[i + 1]));
	}
}

void GameOfLife::printToConsole()
{
	std::cout << "Game!" << std::endl;
	std::vector<std::vector<int>> board(10, std::vector<int>(10, 0));

	for (auto &cell : currentGeneration)
	{
		if (cell.x < 0 || cell.x > 10)
		{
			continue;
		}
		if (cell.y < 0 || cell.y > 10)
		{
			continue;
		}
		board[cell.x][cell.y] = 1;
	}

	for (int x = 0; x < 10; x++)
	{
		for (int y = 0; y < 10; y++)
		{
			std::cout << (board[x][y] == 0 ? '-' : 'o');
		}
		std::cout << std::endl;
	}

	std::cout << std::endl;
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

	std::cout << currentGeneration.size() << " " << potentialCells.size() << std::endl;

	currentGeneration = std::move(nextGeneration);
	nextGeneration.clear();
	potentialCells.clear();
}

int GameOfLife::checkCellExists(const Cell &cell)
{
	return currentGeneration.find(cell) != currentGeneration.end();
}
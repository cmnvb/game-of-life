#include <cstdint>
#include <unordered_set>
#include <unordered_map>
#include <string>

constexpr int64_t MAX = std::numeric_limits<int64_t>::max();
constexpr int64_t MIN = std::numeric_limits<int64_t>::min();

struct Cell
{
public:
	int64_t x;
	int64_t y;

	Cell(int64_t x, int64_t y) : x(x), y(y) {
								 };
};

struct CellHash
{
public:
	std::size_t operator()(const Cell &cell) const
	{
		return std::hash<int64_t>()(cell.x) ^ std::hash<int64_t>()(cell.y);
	}
};

struct CellEqual
{
	bool operator()(const Cell &cellA, const Cell &cellB) const
	{
		return cellA.x == cellB.x && cellA.y == cellB.y;
	}
};

using CellSet = std::unordered_set<Cell, CellHash, CellEqual>;
using NeighbourMap = std::unordered_map<Cell, int, CellHash, CellEqual>;

class GameOfLife
{
private:
	CellSet currentGeneration;
	CellSet nextGeneration;
	NeighbourMap potentialCells;

public:
	void insertCell(const Cell &cell);
	void printToConsole();
	void printToFile(std::string fileName);
	void advanceGeneration();

private:
	int getNeighbourCount(const Cell &cell);
	int checkCellExists(const Cell &cell);
};
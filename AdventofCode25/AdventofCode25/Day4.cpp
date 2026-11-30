#include "Day4.h"

//Example:
/*..@@.@@@@.
@@@.@.@.@@
@@@@@.@.@@
@.@@@@..@.
@@.@@@@.@@
.@@@@@@@.@
.@.@.@.@@@
@.@@@.@@@@
.@@@@@@@@.
@.@.@@@.@.*/

//x = accessible
/*..xx.xx@x.
x@@.@.@.@@
@@@@@.x.@@
@.@@@@..@.
x@.@@@@.@x
.@@@@@@@.@
.@.@.@.@@@
x.@@@.@@@@
.@@@@@@@@.
x.x.@@@.x.*/


namespace Day4
{

	std::string GetInput()
	{
		FileParser parser;
		if (parser.HandleFile("Day4Input.txt"))
		{
			return parser.FileContents();
		}
		return "F";
	}

	void FillLetterMap(std::vector<std::string>& letterMap, std::string& input)
	{

		std::stringstream ss = (std::stringstream)input;
		std::string temp;
		while (std::getline(ss, temp))
		{
			letterMap.push_back(temp);
		}

	}

	// Checks if neighbours have fewer than 4 rolls
	bool IsAccessibleRoll(char neighbours[8])
	{
		int nearbyRolls = 0;
		for (int i = 0; i < 8; i++)
		{
			if (neighbours[i] == '@')
			{
				nearbyRolls++;
			}
		}
		return (nearbyRolls < 4);
	}

	std::vector<Coordinate> FindAccessibleRolls(std::vector<std::string>& letterMap, size_t lineLength, size_t collumbLength)
	{
		// Define relative pos for 8 neighbours
		int dy[] = { -1,-1,-1,0,0,1,1,1 };
		int dx[] = { -1,0,1,-1,1,-1,0,1 };
		std::vector<Coordinate> points;

		for (size_t y = 0; y < collumbLength; y++)
		{
			for (size_t x = 0; x < lineLength; x++)
			{
				if (letterMap[y][x] == '@')
				{
					char neighbours[8] = { 0 }; // Initialise this with null

					for (int i = 0; i < 8; i++)
					{
						int ny = (int)y + dy[i];
						int nx = (int)x + dx[i];

						// Boundary check to ensure neighbour is inside map
						if (ny >= 0 && ny < (int)collumbLength && nx >= 0 && nx < (int)lineLength)
						{
							neighbours[i] = letterMap[ny][nx];
						}
						else
						{
							neighbours[i] = '#';
						}
					}
					if (IsAccessibleRoll(neighbours))
					{
						Coordinate point = { y,x };
						;					points.push_back(point);
					}
				}
			}
		}
		return points;
	}
	void ClearAccessibleRolls(std::vector<std::string>& map, std::vector<Coordinate> indexes)
	{
		for (auto& i : indexes)
		{
			map[i.y][i.x] = '.';
		}
	}

	void SolvePuzzle4B(std::string& input)
	{
		std::vector<std::string> letterMap;
		FillLetterMap(letterMap, input);
		size_t lineLength = letterMap[0].size(); // All lines are equal length so measure length from first line
		size_t collumbLength = letterMap.size(); // Size = number of lines (vector of strings)
		long long removedCount = 0;
		bool hasChanged = false;
		int passes = 0;
		do
		{
			std::cout << "Checking pass: " << passes << "\n";
			hasChanged = false;
			std::vector<Coordinate> accessibleRolls = FindAccessibleRolls(letterMap, lineLength, collumbLength);
			if (accessibleRolls.size() > 0)
			{
				removedCount += accessibleRolls.size();
				ClearAccessibleRolls(letterMap, accessibleRolls);
				hasChanged = true;
				passes++;
			}



		} while (hasChanged);
		std::cout << "Removed: " << removedCount << " rolls" << std::endl;
	}

	/*long long GetAccessibleRolls(std::vector<std::string>& letterMap, size_t lineLength, size_t collumbLength)
	{
		long long accessibleCount = 0;

		// Define relative pos for 8 neighbours
		int dy[] = { -1,-1,-1,0,0,1,1,1 };
		int dx[] = { -1,0,1,-1,1,-1,0,1 };

		for (size_t y = 0; y < collumbLength; y++)
		{
			std::cout << letterMap[y]<<'\n';
			for (size_t x = 0; x < lineLength; x++)
			{
				if (letterMap[y][x] == '@')
				{
					char neighbours[8] = { 0 }; // Initialise this with null

					for (int i = 0; i < 8; i++)
					{
						int ny = (int)y + dy[i];
						int nx = (int)x + dx[i];

						// Boundary check to ensure neighbour is inside map
						if (ny >= 0 && ny < (int)collumbLength && nx >= 0 && nx < (int)lineLength)
						{
							neighbours[i] = letterMap[ny][nx];
						}
						else
						{
							neighbours[i] = '#';
						}
					}
					if (IsAccessibleRoll(neighbours))
					{
						accessibleCount++;
					}
				}
			}
		}
		return accessibleCount;
	}
	*/

	/*void SolvePuzzle(std::string& input)
	{
		try
		{
			std::vector<std::string> letterMap;
			FillLetterMap(letterMap, input);
			size_t lineLength = letterMap[0].size(); // All lines are equal length so measure length from first line
			size_t collumbLength = letterMap.size(); // Size = number of lines (vector of strings)

			long long accessibleCount = GetAccessibleRolls(letterMap, lineLength, collumbLength);

			std::cout << accessibleCount << std::endl;
		}
		catch (std::out_of_range e)
		{
			std::cerr << e.what() << std::endl;
		}

	}
	*/

	void SolveDay4()
	{
		try
		{
			std::string puzzleInput = GetInput();
			if (puzzleInput == "F")
			{
				std::cerr << "Get input failed\n";
				return;
			}
			else
			{
				//SolvePuzzle(puzzleInput);
				SolvePuzzle4B(puzzleInput);
			}
			system("pause");
		}
		catch (std::out_of_range e)
		{
			std::cerr << e.what() << std::endl;
		}

		system("pause");
	}
}

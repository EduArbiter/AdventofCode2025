#pragma once

#include<FileParser/Include/FileParser.h>
#include<string>
#include<algorithm>
#include<iostream>
#include<sstream>


namespace Day4
{
	struct Coordinate
	{
		int y;
		int x;
	};

	std::string GetInput();

	void FillLetterMap(std::vector<std::string>& letterMap, std::string& input);

	bool IsAccessibleRoll(char neighbours[8]);

	std::vector<Coordinate> FindAccessibleRolls(std::vector<std::string>& letterMap, size_t lineLength, size_t collumbLength);

	void ClearAccessibleRolls(std::vector<std::string>& map, std::vector<Coordinate> indexes);

	void SolvePuzzle4B(std::string& input);

	void SolveDay4();

}
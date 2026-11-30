#pragma once

#include<iostream>
#include<string>
#include<FileParser/Include/FileParser.h>
#include<map>
#include<unordered_set>



namespace Day7
{
	using PuzzleMap = std::vector<std::string>;

	std::vector<std::string> GetPuzzleMap();
	void PassBeamThrough(PuzzleMap& map);
	void SolveDay7();
}

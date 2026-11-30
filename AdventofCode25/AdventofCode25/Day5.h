#pragma once

#include<FileParser/Include/FileParser.h>
#include"Ranges.h"
#include<algorithm>


namespace Day5
{
	using namespace M_Ranges;
	std::string GetPuzzleInput();
	void FillRangesandIDList(Ranges& _ranges, std::vector<long long>& _idList);
	void SolvePuzzle();
	void SolveDay5();
}
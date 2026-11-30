#pragma once

#include<iostream>
#include<sstream>
#include<string>
#include<FileParser/Include/FileParser.h>
#include<vector>
#include<algorithm>
#include <iterator>  
#include <cctype>
#include<array>

namespace Day6
{
	constexpr char opsList[] = {'+','*'};
	//, '-', '/'};
	bool isOperator(char c);
	void GetNumsFromString(const std::string& str, std::vector<std::string>& fillTarget);
	void GetOpsFromString(const std::string& str, std::string& fillTarget);
	std::pair<std::string, std::vector<std::string>> ParsePuzzleInput();

	std::vector<std::array<std::string, 4>> StrProblemMap(std::vector<std::string>& nums, size_t lineLength);


	void SolveDay6();

}
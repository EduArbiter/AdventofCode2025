#include"Day6.h"



namespace Day6
{
	const int problemSize = 4;
	using ProblemMap = std::vector<std::array<unsigned long, problemSize>>;
	bool isOperator(char c)
	{
		return (c == opsList[0] || c == opsList[1]);
	}

	void GetOpsFromString(const std::string& str, std::string& fillTarget)
	{
		// I know the ops are near the end so I'll look from 75% through
		size_t mid = str.size() >> 2;
		size_t mStartPos = mid + (mid >> 2);

		for (size_t i = mStartPos; i < str.size(); ++i)
		{
			char c = str[i];
			if (isOperator(c)) { fillTarget += c; }
		}
	}

	void GetNumsFromString(const std::string& str, std::vector<std::string>& fillTarget)
	{
		std::stringstream ss(str);
		std::string buff;
		while (ss >> buff)
		{
			std::string filtered;
			for (char c : buff)
			{
				if (std::isalnum(static_cast<unsigned char>(c))) {
					filtered += c;
				}
			}
			if (!filtered.empty())
			{
				fillTarget.push_back(filtered);
			}
		}
	}
	std::pair<std::string, std::vector<std::string>> ParsePuzzleInput()
	{
		FileParser parser;
		
		if (parser.HandleFile("Day6Input.txt"))
		{
			std::string operators;
			std::string rawText = parser.FileContents();
			std::vector<std::string> numbersString;
			GetNumsFromString(parser.FileContents(),numbersString);
			GetOpsFromString(parser.FileContents(), operators);
			if (!numbersString.empty() && !operators.empty())
			{
				return std::make_pair(operators, numbersString);
			}
		}
		return {};
	}
	
	std::vector<std::array<std::string, 4>> StrProblemMap(std::vector<std::string>& nums, size_t lineLength)
	{
		std::vector<std::array<std::string, 4>> problemMap;
		problemMap.reserve(lineLength);
		
		for (size_t i = 0; i < lineLength; ++i)
		{
			std::array<std::string, problemSize> problem;
			for (int j = 0; j < problemSize; ++j)
			{
				problem[j] = nums[i + (1000 * j)];
			}
			problemMap.push_back(problem);
		}

		return problemMap;
	}

	ProblemMap GetProblemMap(std::pair<std::string, std::vector<std::string>>& opsAndNums)
	{
		auto problemsStrMap = StrProblemMap(opsAndNums.second, opsAndNums.first.size());

		ProblemMap map;
		map.reserve(problemsStrMap.size());

		for (size_t i = 0; i < problemsStrMap.size(); ++i)
		{
			auto numStr = problemsStrMap[i];
			std::array<unsigned long, problemSize> numArr;
			for (size_t j = 0; j < problemSize; ++j)
			{
				numArr[j] = std::stoul(numStr[j]);
			}
			map.push_back(numArr);
		}

		return map;
	}

	unsigned long long GetProblemsTotalValue(const ProblemMap& problems, const std::string& operators)
	{
		unsigned long long total(0);

		for (size_t i = 0; i < problems.size(); ++i)
		{
			auto problem = problems[i];
			switch (operators[i])
			{
			case opsList[0]:
			{
				for (auto& num : problem)
				{
					total += num;
				}
				break;
			}
			case opsList[1]:
			{
				unsigned long long tempTotal(1);
				for (auto& num : problem)
				{
					tempTotal *= num;
				}
				total += tempTotal;
				break;
			}
			default:
			{
				std::cout << "INVALID OPERATOR: " << operators[i] << '\n';
				break;
			}
			}
		}

		return total;
	}

	void SolveDay6()
	{
		auto opsAndNums = ParsePuzzleInput();
		
		auto problemMap = GetProblemMap(opsAndNums);

		unsigned long long total = GetProblemsTotalValue(problemMap, opsAndNums.first);
		
		std::cout << "Total: " << total << '\n';
	}
}

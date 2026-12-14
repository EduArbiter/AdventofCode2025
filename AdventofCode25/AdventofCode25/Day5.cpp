
#include "Day5.h"

namespace Day5
{
	using namespace M_Ranges;
	std::string GetPuzzleInput()
	{
		FileParser parser;
		if (parser.HandleFile("Day5Input.txt"))
		{
			return parser.FileContents();
		}
		return std::string{};
	}

	void FillRangesandIDList(Ranges& _ranges, std::vector<long long>& _idList)
	{
		std::string puzzleInput = GetPuzzleInput(); // Get input as string

		size_t splitPos = puzzleInput.find("\n\n"); // point to split is where the blank line is (\n\n)

		std::stringstream rangeInput = (std::stringstream)puzzleInput.substr(0, splitPos); // Range input is the top half

		std::stringstream idListInput = (std::stringstream)puzzleInput.substr(splitPos + 2, puzzleInput.size() - 1); // id input is the bottom half

		std::string temp;

		std::vector<std::string> rangeStringList;

		while (std::getline(rangeInput, temp))
		{
			rangeStringList.push_back(temp);
		}

		_ranges.ConvertToRanges(rangeStringList); //Let ranges object do its thing


		while (std::getline(idListInput, temp))
		{
			//long long value = std::stoll(temp);
			//std::cout << value << " - 1 == " << value - 1 << '\n';
			_idList.push_back(std::stoll(temp));
		}

		std::cout << "Completed filling Ranges and ID List\n";
	}

	void SolvePuzzle()
	{
		Ranges r;
		std::vector<long long> idList;

		FillRangesandIDList(r, idList);

		long long validIDs = r.ValidIDCount();

		std::cout << "Valid ids: " << validIDs << '\n';

		//std::cout << "id count: " << idList.size() << '\n';

		/*for (auto& i : idList)
		{
			if (r.CheckValidID(i))
			{
				validIDs++;
			}
		}
		std::cout << "Fresh IDs: " << validIDs << std::endl;*/
	}

	void SolveDay5()
	{

		SolvePuzzle();
		
	}
}

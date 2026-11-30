#include "Day7.h"
#include<cassert>
namespace Day7
{
	using PuzzleMap = std::vector<std::string>;
	PuzzleMap GetPuzzleMap()
	{
		FileParser parser;
		if (parser.HandleFile("Day7Input.txt"))
		{
			return parser.ParsedContents();
		}
		return PuzzleMap();
	}

	void CarveInHalf(PuzzleMap& map)
	{
		size_t height = map.size();
		for (size_t y = 0; y < height; ++y)
		{
			std::string& word = map[y];
			size_t width = word.size();
			word = word.substr(width / 2, width);
		}
	}

	void RemoveGaps(PuzzleMap& map)
	{
		PuzzleMap temp;
		size_t height = map.size();
		std::string last = map[height - 1];

		for (size_t y = 0; y < height; y+=2)
		{
			if (y == 2) { temp.push_back(last); }
			std::string word(map[y]);
			temp.push_back(word);
		}

		map = std::move(temp);
		map.push_back(last);
	}

	void ShootBeamThrough(PuzzleMap& map, size_t height, long long& splitCounter)
	{
		std::vector<std::pair<size_t, size_t>> beams;
		std::unordered_set<size_t> nextBeams;
		beams.reserve(map[0].size());
		beams.push_back({ 0,0 });
		
		bool hasDone = false;
		while (!hasDone)
		{
			for (auto& beam : beams)
			{
				char& letter = map[beam.first][beam.second];
				if (letter == '^')
				{
					nextBeams.insert({ beam.second - 1 });
					nextBeams.insert({ beam.second + 1 });
				}
				if (letter == '|')
				{
					nextBeams.insert({ beam.second });
				}
				size_t y = beams[0].first;
				beams.clear();

				for (auto& i : nextBeams)
				{
					beams.push_back({ y , i });
				}
				splitCounter += nextBeams.size();
				nextBeams.clear();
			}
			hasDone = beams[0].first >= height;
		}
	}

	void PassBeamThrough(PuzzleMap& map)
	{
		CarveInHalf(map);
		RemoveGaps(map);

		size_t height = map.size();
		long long splitCount = 0;
		map[0][0] = '|';
		ShootBeamThrough(map, height, splitCount);

		std::cout << "\nSplits: " << splitCount << '\n';
		
		
	}

	/*std::string& prev = map[y - 1];
	std::string& current = map[y];
	size_t width = current.size();
	for (size_t x = 0; x < width; ++x)
	{

	}*/
	/*
	* PuzzleMap other(map);

		for (size_t y = 0; y < map.size() - 1; ++y)
		{
			const std::string& word = map[y];
			for (size_t x = 1; x < word.size(); ++x)
			{
				const char letter = word[x];
				if (letter == '^')
				{
					other[y + 1][x - 1] = '|';
					other[y + 1][x + 1] = '|';
					if (other[y + 2][x - 1] != '^') {
						other[y + 2][x - 1] = '|';
					}
					if (other[y + 2][x + 1] != '^') {
						other[y + 2][x + 1] = '|';
					}
					
				}
				else if (letter == '|')
				{
					other[y + 1][x] = '|';
					if (other[y + 2][x] != '^') {
						other[y + 2][x] = '|';
					}
				}
			}
			std::cout << other[y] << '\n';
		}
	*/
	//{
	//	std::vector<size_t> aboveSplits;
	//	size_t startPos = map[0].find('S');
	//	assert(startPos != std::string::npos);
	//	aboveSplits.push_back(startPos);

	//	for (size_t i = 0; i < map.size(); ++i)
	//	{
	//		char icon = '.';
	//		std::map<size_t, int> newSplits;
	//		//newSplits.reserve(aboveSplits.size() * 2);
	//		std::string& word = map[i];
	//		for (auto potentialSplit : aboveSplits)
	//		{
	//			if (word[potentialSplit] == '^')
	//			{
	//				newSplits.try_emplace(potentialSplit - 1, 1);
	//				newSplits.try_emplace(potentialSplit + 1, 1);
	//				icon = '^';
	//				
	//			}
	//			
	//			
	//		}
	//		for (auto split : newSplits) { aboveSplits.push_back(split.first); }
	//		std::cout << '\n';
	//	}
	//	std::cout << "Splits: " << aboveSplits.size() << '\n';
	//	
	//}

	void SolveDay7()
	{
		PuzzleMap map = std::move(GetPuzzleMap());
		assert(map.size() > 0);
		PassBeamThrough(map);

		
	}
}
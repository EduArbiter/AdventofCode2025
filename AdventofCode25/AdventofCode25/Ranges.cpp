#include "Ranges.h"

#include<map>
#include<algorithm>
#include<ranges>

namespace M_Ranges
{


	void Ranges::ConvertToRanges(std::vector< std::string>& rangesInput)
	{
		std::string temp;
		for (auto& temp : rangesInput)
		{
			rangeList.push_back(ParseSingleRange(temp));
		}
		std::cout << "Range count: " << rangeList.size() << '\n';
	}

	bool Ranges::CheckValidID(long long _id)
	{
		for (auto& range : rangeList)
		{
			if (range.FitsRange(_id))
			{
				return true;
			}
		}
		isFirst = false;
		return false;
	}

	unsigned long long Ranges::ValidIDCount()
	{
		unsigned long long counter(0);

		std::sort(rangeList.begin(), rangeList.end(), Range::Compare);

		std::vector<Range> merged;

		merged.push_back(rangeList[0]);

		for (size_t i = 1; i < rangeList.size(); ++i)
		{
			if (rangeList[i].min <= merged.back().max)
			{
				merged.back().max = std::max(merged.back().max, rangeList[i].max);
			}
			else
			{
				merged.push_back(rangeList[i]);
			}
		}

		for (auto& range : merged)
		{
			counter += (range.max - range.min) + 1;
		}

		//std::map<long long, int> existingIDs;




		return counter;

	}

	Range Ranges::ParseSingleRange(std::string& rangeString)
	{
		std::stringstream ss(rangeString);
		long long low, high;
		char dash;
		ss >> low >> dash >> high;

		return { low, high };
	}

	bool Range::Compare(const Range& left, const Range& right)
	{
		return left.min < right.min;
	}

	bool Range::FitsRange(long long _value)
	{
		return (_value >= min && _value <= max);
	}

	std::ostream& operator<<(std::ostream& os, const Range& _range)
	{
		os << _range.min << " - " << _range.max;
		return os;
	}
}

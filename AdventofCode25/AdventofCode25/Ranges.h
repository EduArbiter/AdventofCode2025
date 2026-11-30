#pragma once
#include<string>
#include<vector>
#include <iostream>
#include<ostream>
#include<sstream>

namespace M_Ranges
{

	struct Range
	{
		long long min;
		long long max;

		static bool Compare(const Range& left, const Range& right);

		friend std::ostream& operator<<(std::ostream& os, const Range& _range);

		bool FitsRange(long long _value);
	};

	class Ranges
	{

	public:
		// Members / Get functions
		bool isFirst = true;
		// Constructors
		Ranges() = default;
		~Ranges() = default;

		// Methods
		void ConvertToRanges(std::vector< std::string>& rangesInput);
		bool CheckValidID(long long _id);
		unsigned long long ValidIDCount();

	private:
		std::vector<Range> rangeList;
		Range ParseSingleRange(std::string& rangeString);
	};

}


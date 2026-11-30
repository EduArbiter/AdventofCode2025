#pragma once
#include<FileParser/Include/FileParser.h>

#include<memory>
//#include<vector>

namespace M_RangeHandler
{
	struct Range
	{
	public:
		long long _min;
		long long _max;
	};

	class RangeHandler
	{
	public:
		//Members/Get functions
		long long TotalOfInvalid() const;
		//Constructors
		RangeHandler();
		~RangeHandler();

		//Methods
		bool LoadRanges(std::string& fileName);
	private:
		//Members
		long long totalOfInvalid = 0;
		std::unique_ptr<FileParser> m_parser;
		//Methods
		std::vector<Range> GetRanges();
		Range ParseSingleRange(std::string& rangeString);
		bool IsInvalidID(long long id);
	};
}


#pragma once
#include<string>
#include<vector>

namespace Day3
{
	class BatteryBank
	{
	public:
		//Members / Get Functions
		long long GetJoltageValue() const;
		//Constructors
		BatteryBank(const std::string& label);
		~BatteryBank() = default;

		//Methods
	private:
		//Members
		long long m_joltageValue;
		//Methods
		void SolveForJoltage(const std::string& label);
		std::vector<int> ParseToInt(const std::string& label);

	};
}


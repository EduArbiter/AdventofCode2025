#include "BatteryBank.h"
#include<iostream>
namespace Day3
{

	long long BatteryBank::GetJoltageValue() const
	{
		return m_joltageValue;
	}

	BatteryBank::BatteryBank(const std::string& label)
	{
		SolveForJoltage(label);
	}

	void BatteryBank::SolveForJoltage(const std::string& label)
	{
		int length = label.length();
		const int targetSize = 12;
		int discards = length - targetSize;
		int lastDigit = 0;
		int numbersLeft = targetSize;
		std::vector<int> result;

		std::vector<int> numbers = ParseToInt(label);
		for (int digit : numbers) {
			// While we have discards left AND the current digit is bigger 
			// than the last one we picked, swap them!
			while (discards > 0 && !result.empty() && result.back() < digit) {
				result.pop_back();
				discards--;
			}
			result.push_back(digit);
		}

		// Ensure we only take the first 12 (in case we didn't use all discards)
		long long finalValue = 0;
		for (int i = 0; i < 12; i++) {
			finalValue = (finalValue * 10) + result[i];
		}
		m_joltageValue = finalValue;

	}

	std::vector<int> BatteryBank::ParseToInt(const std::string& label)
	{
		std::vector<int> numbers;
		for (const char& letter : label)
		{
			// Subtract the ASCII value of '0' from the character
			// Example: '5' (53) - '0' (48) = 5
			numbers.push_back(letter - '0');
		}
		return numbers;
	}
}

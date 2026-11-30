
#include "Day3.h"

namespace Day3
{

    void SolveDay3()
    {
        std::vector<BatteryBank> banks;
        long long totalJoltage = 0;
        std::unique_ptr<FileParser> parser(new FileParser());
        if (parser->HandleFile("Day3Input.txt"))
        {
            for (auto line : parser->ParsedContents())
            {
                //std::cout << line << "\n";
                banks.push_back(BatteryBank(line));
            }
        }
        for (auto& bank : banks)
        {
            totalJoltage += bank.GetJoltageValue();
        }
        std::cout << "Answer: " << totalJoltage << std::endl;
    }
}

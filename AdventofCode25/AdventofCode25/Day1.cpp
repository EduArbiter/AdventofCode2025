
#include "Day1.h"

namespace Day1
{

    int zeroCount = 0;

    int GetNewDialValue(int currentValue, std::string& instruction)
    {
        int valueToMove = std::stoi(instruction.substr(1));
        int newValue(0);

        if (instruction[0] == 'R') {
            // How many 100-mark boundaries did we cross?
            // (Position + Move) / 100 gives the new "hundreds" digit
            zeroCount += (currentValue + valueToMove) / 100;
            newValue = (currentValue + valueToMove) % 100;
        }
        else if (instruction[0] == 'L') {
            // For Left, we see how many times we go "under" a 100-mark.
            // We simulate the move step-by-step or use this math:
            int remaining = valueToMove;
            while (remaining > 0) {
                if (currentValue == 0) {
                    // If we are at 0 and move Left, we immediately cross into the previous '100'
                    currentValue = 100;
                }

                if (remaining >= currentValue) {
                    zeroCount++;
                    remaining -= currentValue;
                    currentValue = 0; // We hit the zero mark
                }
                else {
                    currentValue -= remaining;
                    remaining = 0;
                }
            }
            newValue = currentValue;
        }

        return newValue;
    }

    void SolveDay1()
    {
        int dialValue = 50;

        //bool isRunning = true;
        const std::string nameOfFile = "PuzzleInput.txt";
        std::unique_ptr<FileParser> parser(new FileParser());
        std::vector<std::string> ParsedContents;

        if (parser->HandleFile(nameOfFile))
        {
            if (parser->HasOpened() && parser->HasParsed())
            {
                try
                {
                    ParsedContents = parser->ParsedContents();
                }
                catch (std::bad_exception e)
                {
                    std::cerr << e.what() << std::endl;
                    system("pause");
                    return;
                }
            }
            else
            {
                std::cerr << "File opened: " << parser->HasOpened()
                    << "\nFile parsed: " << parser->HasParsed() << std::endl;
            }
        }
        std::cout << "Starting value: " << dialValue << std::endl;
        for (auto instruction : ParsedContents)
        {
            std::cout << instruction << "\n";
            dialValue = GetNewDialValue(dialValue, instruction);
            std::cout << dialValue << "\n";
            /*if (dialValue == 0) { zeroCount+=1; }*/ //Part1
        }
        std::cout << std::endl;
        std::cout << "Password is: " << zeroCount << std::endl;
        system("pause");
    }
}


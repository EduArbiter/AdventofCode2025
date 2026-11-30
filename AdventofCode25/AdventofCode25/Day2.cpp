
#include "Day2.h"

namespace Day2
{
    using namespace M_RangeHandler;
    void SolveDay2()
    {
        std::string fileName = "Day2Input.txt";
        std::unique_ptr<RangeHandler> handler(new RangeHandler());
        if (handler->LoadRanges(fileName))
        {
            std::cout << "Answer: " << handler->TotalOfInvalid() << std::endl;
        }
    }
}


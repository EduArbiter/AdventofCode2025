#include "RangeHandler.h"
#include <sstream>
#include<iostream>

namespace M_RangeHandler
{

    long long RangeHandler::TotalOfInvalid() const
    {
        return totalOfInvalid;
    }

    RangeHandler::RangeHandler()
        : m_parser(std::make_unique<FileParser>()), totalOfInvalid(0)
    {
    }

    RangeHandler::~RangeHandler() = default;

    bool RangeHandler::LoadRanges(std::string& fileName)
    {
        if (m_parser->HandleFile(fileName))
        {
            std::vector<Range> allRanges = GetRanges();
            for (auto range : allRanges)
            {
                std::cout << "Checking range: " << range._min << "-" << range._max << "\n";
                for (long long i = range._min; i <= range._max; i++)
                {

                    if (IsInvalidID(i))
                    {
                        totalOfInvalid += i;
                        //std::cout << i << " is invalid, adding to total.\n";
                    }
                    else
                    {
                        //std::cout << i << "is valid, ignoring\n";
                    }
                }
            }
            return true;
        }
        return false;
    }

    std::vector<Range> RangeHandler::GetRanges() {
        std::string content = m_parser->FileContents();
        std::cout << content << "\n";
        std::stringstream ss(content);
        std::string token;

        std::vector<Range> rangeObjects;

        // 1. Get the chunk "2-4"
        while (std::getline(ss, token, ',')) {
            // 2. Parse it into the struct immediately
            std::stringstream rangeSS(token);
            long long low, high;
            char dash;

            if (rangeSS >> low >> dash >> high) {
                rangeObjects.push_back({ low, high });
            }
        }
        return rangeObjects;
        // At this point, 'content' and 'token' go out of scope and are freed.
        // Only the vector of structs remains.
    }

    Range RangeHandler::ParseSingleRange(std::string& rangeString)
    {
        std::stringstream ss(rangeString);
        int low, high;
        char dash;
        ss >> low >> dash >> high;

        return { low, high };
    }

    bool RangeHandler::IsInvalidID(long long id) {
        std::string s = std::to_string(id);
        int L = s.length();

        // A pattern must repeat AT LEAST twice, 
        // so the largest possible pattern is half the string.
        for (int P = 1; P <= L / 2; ++P) {
            if (L % P == 0) {
                std::string pattern = s.substr(0, P);
                bool match = true;

                // Check every subsequent chunk of size P
                for (int i = P; i <= L - P; i += P) {
                    // compare(position, length, string_to_compare)
                    if (s.compare(i, P, pattern) != 0) {
                        match = false;
                        break;
                    }
                }

                if (match) return true;
            }
        }
        return false;
    }
}

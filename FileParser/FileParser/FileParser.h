#pragma once

#include <fstream>
#include <vector>
#include <iostream>
#include <string>
#include<sstream>

class FileParser
{
public:
	//Members/Get functions
	const bool HasOpened() const;
	const bool HasParsed() const;
	const std::fstream& File() const;
	std::string FileContents() const;
	std::vector<std::string> ParsedContents() const;

	////Constructors //Might stick with implicit ones
	//FileParser();
	//~FileParser();

	//Methods
	bool HandleFile(const std::string& _fileName);
	
private:
	//Members
	bool m_hasOpened = false;
	bool m_hasParsed = false;
	std::string m_fileContents;
	std::fstream m_file;
	std::vector<std::string> m_parsedContents;
	//Methods
	bool LoadFile(const std::string& _fileName);
	bool ReadFile();
};


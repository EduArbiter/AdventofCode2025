
#include "FileParser.h"


#pragma region FileParser

#pragma region Get functions
const bool FileParser::HasOpened() const
{
	return m_hasOpened;
}
const bool FileParser::HasParsed() const
{
	return m_hasParsed;
}
const std::fstream& FileParser::File() const
{
	return m_file;
}

std::string FileParser::FileContents() const
{
	return m_fileContents;
}

std::vector<std::string> FileParser::ParsedContents() const
{
	if (m_hasOpened && m_hasParsed && m_parsedContents.size() > 0)
	{
		return m_parsedContents;
	}
	else
	{
		return std::vector<std::string>{};
	}
}

FileParser::~FileParser()
{
	if (m_hasOpened && m_file.is_open())
	{
		m_file.close();
	}
}

#pragma endregion


bool FileParser::HandleFile(const std::string& _fileName)
{
	if (LoadFile(_fileName))
	{
		std::cout << "File done loading\n";
		if (ReadFile())
		{
			std::cout << "File done parsing\n";
			return true;
		}
	}
	return false;
}

//Opens a file with the provided name, returns success result
bool FileParser::LoadFile(const std::string& fileName)
{
	//Open file with the provided name
	m_file.open(fileName, std::ios::in);
	m_hasOpened = (m_file.is_open() && m_file.good());
	
	return m_hasOpened;  //Return true on success
}

bool FileParser::ReadFile()
{
	if (!m_file.is_open()) { std::cerr << "File can't be read, not open\n"; return false; }
	
	std::stringstream buffer;
	buffer << m_file.rdbuf();
	m_fileContents = buffer.str();

	// Strip the wierd TF-8 BOM if present
	if(m_fileContents.size() >= 3 &&
		static_cast<unsigned char>(m_fileContents[0]) == 0xEF &&
		static_cast<unsigned char>(m_fileContents[1]) == 0xBB &&
		static_cast<unsigned char>(m_fileContents[2]) == 0xBF)
	{
		m_fileContents.erase(0, 3);
	}

	m_parsedContents.clear();
	std::stringstream contentsStream(m_fileContents);
	std::string line;

	while (std::getline(contentsStream, line))
	{
		m_parsedContents.push_back(line);
	}

	m_file.close();
	m_hasParsed = true;
	return true;
}

#pragma endregion


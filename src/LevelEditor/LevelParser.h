#pragma once
#include <string>
#include <sstream>
#include <fstream>
#include <utility>

class LevelParser
{
public:
	LevelParser(std::string path);
	~LevelParser();

public:
	bool IsParsed() const;
	std::pair<std::string, std::string> GetNextKeyValue();
	
private:
	bool IsSkippable(const std::string& symbol);
	bool ParseKeyValue(const std::string& line, std::string& key, std::string& value);

private:
	std::ifstream m_file;
	bool m_is_parsed;
	char m_key_symbol;
};


#include "LevelParser.h"

LevelParser::LevelParser(std::string path)
	: m_is_parsed(false),
	m_key_symbol('=')
{
	m_file.open(path);
}

LevelParser::~LevelParser()
{
	m_file.close();
}

bool LevelParser::IsParsed() const {
	return m_is_parsed;
}

std::pair<std::string, std::string> LevelParser::GetNextKeyValue()
{
	std::string next_line;
	while (std::getline(m_file, next_line))
	{
		if (IsSkippable(next_line))
		{
			continue;
		}

		std::string key;
		std::string value;
		if (ParseKeyValue(next_line, key, value))
		{
			return std::make_pair(key, value);
		}
	}
	m_is_parsed = true;
	return std::make_pair("eof", "-1");
}

bool LevelParser::IsSkippable(const std::string& symbol)
{
	if (symbol[0] == '"' || symbol[0] == '[' || symbol[0] == ' ')
	{
		return true;
	}
	return false;
}

bool LevelParser::ParseKeyValue(const std::string& line, std::string& key, std::string& value)
{
	std::stringstream line_substr(line);
	if (std::getline(line_substr, key, m_key_symbol))
	{	
		if (std::getline(line_substr, value))
		{
			if (value[0] == '{')
			{
				value = "";
				std::string buffer;
				while (std::getline(m_file, buffer))
				{
					if (buffer[0] == '}')
					{
						break;
					}
					value.append(buffer);
				}
			}
			return true;
		}
	}
	return false;
}


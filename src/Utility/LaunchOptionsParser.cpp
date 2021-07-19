#include "LaunchOptionsParser.h"

LaunchOptionsParser::LaunchOptionsParser(int argc, char** argv)
	: m_is_parsed(false)
{
	if ((argc - 1) % 2 == 0 && argc > 2)
	{
		m_is_parsed = true;
		for (int i = 1; i < argc; i += 2)
		{
			m_options.insert({std::string(argv[i]), std::string(argv[i + 1])});
		}
	}
}

bool LaunchOptionsParser::IsParsed() const
{
	return m_is_parsed;
}

bool LaunchOptionsParser::IsKeyExist(const std::string& key) const
{
	if (m_options.find(key) != m_options.end())
	{
		return true;
	}
	return false;
}

std::string LaunchOptionsParser::GetValue(const std::string& key) const
{
	return m_options.at(key);
}

void GetCustomWindowSize(const LaunchOptionsParser& parser, int& width, int& height)
{
	if (parser.IsParsed())
	{
		if (parser.IsKeyExist("-window"))
		{
			std::stringstream key(parser.GetValue("-window"));
			key >> width;
			key.ignore(1);
			key >> height;
		}
	}
}


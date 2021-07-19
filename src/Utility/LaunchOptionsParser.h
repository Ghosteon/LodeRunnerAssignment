#pragma once
#include <string>
#include <sstream>
#include <unordered_map>

class LaunchOptionsParser
{
public:
	LaunchOptionsParser(int argc, char** argv);

public:
	bool IsParsed() const;
	bool IsKeyExist(const std::string& key) const;
	std::string GetValue(const std::string& key) const;

private:
	bool m_is_parsed;
	std::unordered_map<std::string, std::string> m_options;
};

void GetCustomWindowSize(const LaunchOptionsParser& parser, int& width, int& height);


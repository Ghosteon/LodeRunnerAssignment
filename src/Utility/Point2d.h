#pragma once
#include <xhash>

struct Point2d
{
	Point2d(int x = 0, int y = 0);

	int x;
	int y;

	bool operator==(const Point2d& rhs) const;
	Point2d operator*(int rhs);
	Point2d operator/(int rhs);
	
	struct Hash
	{
		std::size_t operator()(const Point2d& rhs) const;
	};
};


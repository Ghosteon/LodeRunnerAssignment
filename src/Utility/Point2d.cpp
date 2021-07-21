#include "Point2d.h"

Point2d::Point2d(int x, int y)
	: x(x),
	y(y)
{
}

bool Point2d::operator==(const Point2d& rhs) const
{
    if (x == rhs.x && y == rhs.y)
    {
        return true;
    }
    return false;
}

Point2d Point2d::operator*(int rhs)
{
    return Point2d(x * rhs, y * rhs);
}

Point2d Point2d::operator/(int rhs)
{
    return Point2d(x / rhs, y / rhs);
}

std::size_t Point2d::Hash::operator()(const Point2d& rhs) const
{
    std::size_t xHash = std::hash<int>()(rhs.x);
    std::size_t yHash = std::hash<int>()(rhs.y) << 1;
    return xHash ^ yHash;
}


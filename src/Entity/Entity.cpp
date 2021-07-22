#include "Entity.h"

Entity::Entity(int x, int y)
{
	SetPosition(Point2d(x, y));
}

Entity::Entity(const Point2d& pos)
{
	SetPosition(pos);
}

int Entity::GetPosX() const
{
	return m_position.x;
}

int Entity::GetPosY() const
{
	return m_position.y;
}

Point2d Entity::GetPosition() const
{
	return m_position;
}

void Entity::SetPosX(int x)
{
	m_position.x = x;
}

void Entity::SetPosY(int y)
{
	m_position.y = y;
}

void Entity::SetPosition(const Point2d& pos)
{
	m_position = pos;
}


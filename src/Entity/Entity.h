#pragma once
#include "../Utility/Point2d.h"
#include "Framework.h"

class Entity
{
public:
	Entity(int x = 0, int y = 0);
	Entity(const Point2d& pos);

public:
	virtual Sprite* GetSprite() const = 0;

	int GetPosX() const;
	int GetPosY() const;
	Point2d GetPosition() const;
	void SetPosX(int x);
	void SetPosY(int y);
	void SetPosition(const Point2d& pos);

private:
	Point2d m_position;
};


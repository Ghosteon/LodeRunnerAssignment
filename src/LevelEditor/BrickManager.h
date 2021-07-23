#pragma once
#include <unordered_map>

#include "Framework.h"
#include "Brick.h"
#include "../Utility/Animation.h"
#include "../Utility/Point2d.h"

class BrickManager
{
public:
	BrickManager();

public:
	void AddRecoveryFrame(const char* path);
	void AddBreakingFrame(const char* path);
	void AddBlock(const Point2d& pos);
	void Update();
	bool Find(const Point2d& pos) const;
	void Clear();

	Sprite* GetSprite(const Point2d& pos) const;

private:
	std::unordered_map<Point2d, Brick, Point2d::Hash> m_brick;
	Animation m_start_tmpl;
	Animation m_end_tmpl;
};


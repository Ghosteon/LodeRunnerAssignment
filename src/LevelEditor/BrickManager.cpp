#include "BrickManager.h"

BrickManager::BrickManager()
	: m_start_tmpl(80),
	m_end_tmpl(150)
{
}

void BrickManager::AddRecoveryFrame(const char* path)
{
	m_end_tmpl.AddFrame(path);
}

void BrickManager::AddBreakingFrame(const char* path)
{
	m_start_tmpl.AddFrame(path);
}

void BrickManager::AddBlock(const Point2d& pos)
{
	if (!Find(pos))
	{
		m_brick.insert({ pos, Brick(m_start_tmpl, m_end_tmpl) });
	}
}

void BrickManager::Update()
{
	for (auto& brick : m_brick)
	{
		brick.second.Update();
		if (brick.second.IsFinished())
		{
			m_brick.erase(brick.first);
			break;
		}
	}
}

Sprite* BrickManager::GetSprite(const Point2d& pos) const
{
	return m_brick.at(pos).GetSprite();
}

bool BrickManager::Find(const Point2d& pos) const
{
	if (m_brick.find(pos) != m_brick.end())
	{
		return true;
	}
	return false;
}

void BrickManager::Clear()
{
	m_brick.clear();
}


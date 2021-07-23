#include "Gold.h"

Gold::Gold(const Point2d& pos)
	: Entity(pos),
	m_animation(200)
{
}

Sprite* Gold::GetSprite() const
{
	return m_animation.GetCurrentFrame();
}

void Gold::AddAnimationFrame(const char* path)
{
	m_animation.AddFrame(path);
}

void Gold::Update()
{
	m_animation.PlayAnimation();
}


#include "Animation.h"

Animation::Animation(unsigned int animation_speed)
	: m_current_stage(0),
	m_timer(getTickCount()),
	m_animation_speed(animation_speed)
{
}

Animation::~Animation()
{
	//for (auto sprite : m_framelist)
	//{
	//	destroySprite(sprite);
	//}
}

void Animation::AddFrame(const char* path)
{
	m_framelist.push_back(createSprite(path));
}

Sprite* Animation::GetCurrentFrame() const
{
	return m_framelist[m_current_stage];
}

std::size_t Animation::GetCurrentStage() const
{
	return m_current_stage + 1;
}

std::size_t Animation::GetMaxStage() const
{
	return m_framelist.size();
}

void Animation::PlayAnimation()
{
	if (IsNextFrameReady())
	{
		Update();
	}
}

void Animation::ResetStage()
{
	m_current_stage = 0;
}

bool Animation::IsNextFrameReady()
{
	if (m_animation_speed == 0)
	{
		return true;
	}
	else if (getTickCount() - m_timer >= m_animation_speed)
	{
		m_timer = getTickCount();
		return true;
	}
	return false;
}

void Animation::Update()
{
	if (m_current_stage >= m_framelist.size() - 1)
	{
		ResetStage();
	}
	else
	{
		++m_current_stage;
	}
}


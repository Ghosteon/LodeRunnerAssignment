#include "Brick.h"

Brick::Brick(Animation start, Animation end)
	: m_timer(0),
	m_delay_empty(3000),
	m_start(start),
	m_end(end),
	m_state(State::DESTROYING)
{
}

void Brick::Update()
{
	if (m_state == State::DESTROYING)
	{
		m_start.PlayAnimation();
	}
	else if (m_state == State::RECOVERING)
	{
		m_end.PlayAnimation();
	}
}

Sprite* Brick::GetSprite() const
{
	if (m_state == State::RECOVERING)
	{
		return m_end.GetCurrentFrame();
	}
	else 
	{
		return m_start.GetCurrentFrame();
	}
}

bool Brick::IsFinished()
{
	if (m_start.GetCurrentStage() == m_start.GetMaxStage() && m_state == State::DESTROYING)
	{
		m_timer = getTickCount();
		m_state = State::HOLDING;
	}
	else if (getTickCount() - m_timer >= m_delay_empty && m_state == State::HOLDING)
	{
		m_state = State::RECOVERING;
	}
	else if (m_end.GetCurrentStage() == m_end.GetMaxStage() && m_state == State::RECOVERING)
	{
		m_state = State::DONE;
		return true;
	}
	return false;
}


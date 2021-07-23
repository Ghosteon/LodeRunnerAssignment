#include "Actor.h"

Actor::Actor()
	: m_max_width(0),
	m_max_height(0),
	m_hitbox(0),
	m_state(Actor::State::WALKING_RIGHT),
	m_timer(getTickCount()),
	m_speed(300),
	m_step(2),
	m_dead(false)
{
}

int Actor::GetHitbox() const
{
	return m_hitbox;
}

void Actor::SetMaxWidth(int width)
{
	m_max_width = width;
}

void Actor::SetMaxHeight(int height)
{
	m_max_height = height;
}

void Actor::SetHitbox(int hitbox)
{
	m_hitbox = hitbox;
}

void Actor::SetDead(bool state)
{
	m_dead = state;
}

void Actor::SetSpeed(int speed)
{
	m_speed = speed;
}

bool Actor::IsDead() const
{
	return m_dead;
}

Actor::State Actor::GetCurrentState() const
{
	return m_state;
}

Sprite* Actor::GetSprite() const
{
	return m_animation.at(m_state).GetCurrentFrame();
}

void Actor::Move(const LevelContainer& level, FRKey key)
{
	if (getTickCount() - m_timer >= m_speed / 10)
	{
		m_timer = getTickCount();
		if (IsDying(level))
		{
			return;
		}
		else if (IsFalling(level))
		{
			return;
		}
		switch (key)
		{
		case FRKey::RIGHT:
			MoveRight(level);
			break;
		case FRKey::LEFT:
			MoveLeft(level);
			break;
		case FRKey::UP:
			MoveUp(level);
			break;
		case FRKey::DOWN:
			MoveDown(level);
			break;
		}
		ResetAllAnimationsExcept(m_state);
	}
}

void Actor::AddAnimationFrame(Actor::State state, const char* path)
{
	if (m_animation.find(state) == m_animation.end())
	{
		m_animation[state] = Animation(80);
	}
	m_animation[state].AddFrame(path);
}

void Actor::ResetAllAnimationsExcept(Actor::State state)
{
	for (auto& animation : m_animation)
	{
		if (animation.first == state)
		{
			continue;
		}
		animation.second.ResetStage();
	}
}

void Actor::MoveRight(const LevelContainer& level)
{
	if (GetPosX() + m_step <= m_max_width &&
		(CheckRight(level) == BlockType::EMPTY ||
			CheckRight(level) == BlockType::LADDER ||
			CheckRight(level) == BlockType::ROPE))
	{
		SetPosX(GetPosX() + m_step);
		if (CheckCurrent(level) == BlockType::EMPTY)
		{
			m_state = Actor::State::WALKING_RIGHT;
		}
		else if (CheckCurrent(level) == BlockType::ROPE)
		{
			m_state = Actor::State::ROPE_RIGHT;
		}
		m_animation[m_state].PlayAnimation();
	}
	NormalizeByHeight(level);
}

void Actor::MoveLeft(const LevelContainer& level)
{
	if (GetPosX() - m_step >= 0 &&
		(CheckLeft(level) == BlockType::EMPTY ||
			CheckLeft(level) == BlockType::LADDER ||
			CheckLeft(level) == BlockType::ROPE))
	{
		SetPosX(GetPosX() - m_step);
		if (CheckCurrent(level) == BlockType::EMPTY)
		{
			m_state = Actor::State::WALKING_LEFT;
		}
		else if (CheckCurrent(level) == BlockType::ROPE)
		{
			m_state = Actor::State::ROPE_LEFT;
		}
		m_animation[m_state].PlayAnimation();
	}
	NormalizeByHeight(level);
}

void Actor::MoveUp(const LevelContainer& level)
{
	if (GetPosY() - m_step / 2 >= 0 &&
		(CheckCurrent(level) == BlockType::LADDER ||
		CheckBottom(level, m_step / 2) == BlockType::LADDER))
	{
		SetPosY(GetPosY() - m_step / 2);
		NormalizeByWidth();
		m_state = Actor::State::ON_LADDER;
		m_animation[m_state].PlayAnimation();
	}
}

void Actor::MoveDown(const LevelContainer& level)
{
	if (CheckCurrent(level) == BlockType::ROPE &&
		CheckBottom(level) == BlockType::EMPTY)
	{
		SetPosY(GetPosY() + m_hitbox);
	}
	if (GetPosY() + m_step / 2 <= m_max_height &&
		((CheckCurrent(level) == BlockType::LADDER ||
		CheckCurrent(level) == BlockType::EMPTY ||
		CheckCurrent(level) == BlockType::ROPE) && 
		CheckBottom(level) == BlockType::LADDER))
	{
		SetPosY(GetPosY() + m_step / 2);
		NormalizeByWidth();
		m_state = Actor::State::ON_LADDER;
		m_animation[m_state].PlayAnimation();
	}
}

bool Actor::IsDying(const LevelContainer& level)
{
	if (CheckCurrent(level) == BlockType::BRICK || m_dead)
	{
		m_dead = true;
		m_state = Actor::State::DYING;
		if (m_animation[m_state].GetCurrentStage() == m_animation[m_state].GetMaxStage())
		{
			return true;
		}
		m_animation[m_state].PlayAnimation();
		return true;
	}
	return false;
}

bool Actor::IsFalling(const LevelContainer& level)
{
	if (((CheckBottom(level) == BlockType::EMPTY || 
		CheckBottom(level) == BlockType::ROPE ||
		CheckBottom(level) == BlockType::EVENT) &&
		CheckCurrent(level) != BlockType::ROPE) &&
		GetPosY() < m_max_height)
	{
		SetPosX(((GetPosX() + m_hitbox / 2) / GetHitbox()) * GetHitbox());
		SetPosY(GetPosY() + m_step);
		m_state = Actor::State::FALLING;
		m_animation[m_state].PlayAnimation();
		return true;
	}
	return false;
}

void Actor::NormalizeByWidth()
{
	SetPosX(((GetPosX() + m_hitbox / 2) / m_hitbox) * m_hitbox);
}

void Actor::NormalizeByHeight(const LevelContainer& level)
{
	if (CheckBottom(level) == BlockType::BRICK ||
		CheckCurrent(level) == BlockType::ROPE ||
		CheckBottom(level) == BlockType::UNBREAKABLE)
	{
		SetPosY((GetPosY() / m_hitbox) * m_hitbox);
	}
}

BlockType Actor::CheckCurrent(const LevelContainer& level, int step) const
{
	return level.GetBlock((GetPosY() + step) / m_hitbox,
		(GetPosX() + m_hitbox / 2 + step) / GetHitbox());
}

BlockType Actor::CheckRight(const LevelContainer& level, int step) const
{
	return level.GetBlock(GetPosY() / m_hitbox, (GetPosX() + step) / GetHitbox() + 1);
}

BlockType Actor::CheckLeft(const LevelContainer& level, int step) const
{
	return level.GetBlock(GetPosY() / m_hitbox, (GetPosX() - step - 1) / GetHitbox());
}

BlockType Actor::CheckTop(const LevelContainer& level, int step) const
{
	return level.GetBlock((GetPosY() - step) / m_hitbox - 1, GetPosX() / GetHitbox());
}

BlockType Actor::CheckBottom(const LevelContainer& level, int step) const
{
	return level.GetBlock((GetPosY() - step) / m_hitbox + 1, (GetPosX() + GetHitbox() / 2) / GetHitbox());
}


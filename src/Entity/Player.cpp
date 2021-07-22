#include "Player.h"

Player::Player()
	: m_collected_gold(0)
{
}

void Player::CheckGoldCollision(std::vector<Gold>& gold)
{
	if (gold.size() > 0)
	{
		auto it = std::find_if(gold.begin(), gold.end(), [this](Gold& g)
		{
			return g.GetPosX() == GetPosX() && g.GetPosY() == GetPosY();
		});
		if (it != gold.end())
		{
			gold.erase(it);
			++m_collected_gold;
		}
	}
}

void Player::CheckGuardCollision(const std::vector<Guard>& guard) 
{
	if (IsDead())
	{
		return;
	}
	for (const auto& g : guard)
	{
		if (g.GetPosX() == GetPosX() && g.GetPosY() == GetPosY())
		{
			SetDead(true);
			return;
		}
	}
}

int Player::GetCollectedGold() const
{
	return m_collected_gold;
}

void Player::Dig(LevelContainer& level, FRMouseButton mouse_key)
{
	if (mouse_key == FRMouseButton::LEFT)
	{
		if (GetCurrentState() == Actor::State::WALKING_LEFT)
		{
			DigBottomLeft(level);
		}
		if (GetCurrentState() == Actor::State::WALKING_RIGHT)
		{
			DigBottomRight(level);
		}
	}
}

BlockType Player::CheckBottomRight(const LevelContainer& level) const
{
	return level.GetBlock(GetPosY() / GetHitbox() + 1, GetPosX() / GetHitbox() + 2);
}

BlockType Player::CheckBottomLeft(const LevelContainer& level) const
{
	return level.GetBlock(GetPosY() / GetHitbox() + 1, GetPosX() / GetHitbox() - 1);
}

void Player::DigBottomRight(LevelContainer& level)
{
	if (CheckBottomRight(level) == BlockType::BRICK)
	{
		return level.RemoveBlock(Point2d(GetPosY() / GetHitbox() + 1, GetPosX() / GetHitbox() + 2));
	}
}

void Player::DigBottomLeft(LevelContainer& level)
{
	if (CheckBottomLeft(level) == BlockType::BRICK)
	{
		return level.RemoveBlock(Point2d(GetPosY() / GetHitbox() + 1, GetPosX() / GetHitbox() - 1));
	}
}


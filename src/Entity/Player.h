#pragma once
#include "Actor.h"
#include "Guard.h"
#include "../Utility/Animation.h"
#include "Framework.h"

class Player
	: public Actor
{
public:
	Player();

	virtual void CheckGoldCollision(std::vector<Gold>& gold) override;
	void CheckGuardCollision(const std::vector<Guard>& guard);
	int GetCollectedGold() const;
	void Dig(LevelContainer& level, FRMouseButton mouse_key);

private:
	BlockType CheckBottomRight(const LevelContainer& level) const;
	BlockType CheckBottomLeft(const LevelContainer& level) const;
	void DigBottomRight(LevelContainer& level);
	void DigBottomLeft(LevelContainer& level);
	
private:
	int m_collected_gold;
};


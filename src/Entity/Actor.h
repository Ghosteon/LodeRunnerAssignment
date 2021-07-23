#pragma once
#include <unordered_map>
#include <algorithm>

#include "Entity.h"
#include "Gold.h"
#include "../Utility/Animation.h"
#include "../LevelEditor/LevelContainer.h"

class Actor
	: public Entity
{
public:
	enum class State
	{
		WALKING_RIGHT,
		WALKING_LEFT,
		ROPE_RIGHT,
		ROPE_LEFT,
		ON_LADDER,
		FALLING,
		DYING
	};

public:
	Actor();

	virtual Sprite* GetSprite() const override;
	virtual void CheckGoldCollision(std::vector<Gold>& gold) = 0;

	void Move(const LevelContainer& level, FRKey key);
	void AddAnimationFrame(Actor::State state, const char* path);

public:
	void SetMaxWidth(int width);
	void SetMaxHeight(int height);
	void SetHitbox(int hitbox);
	void SetDead(bool state);
	void SetSpeed(int speed);
	bool IsDead() const;
	bool IsDying(const LevelContainer& level);
	int GetHitbox() const;
	State GetCurrentState() const;

private:
	void ResetAllAnimationsExcept(Actor::State state);

	void MoveRight(const LevelContainer& level);
	void MoveLeft(const LevelContainer& level);
	void MoveUp(const LevelContainer& level);
	void MoveDown(const LevelContainer& level);
	bool IsFalling(const LevelContainer& level);

	void NormalizeByWidth();
	void NormalizeByHeight(const LevelContainer& level);

protected:
	BlockType CheckCurrent(const LevelContainer& level, int step = 0) const;
	BlockType CheckRight(const LevelContainer& level, int step = 0) const;
	BlockType CheckLeft(const LevelContainer& level, int step = 0) const;
	BlockType CheckTop(const LevelContainer& level, int step = 0) const;
	BlockType CheckBottom(const LevelContainer& level, int step = 0) const;

private:
	int m_max_width;
	int m_max_height;
	int m_hitbox;

	Actor::State m_state;
	std::unordered_map<Actor::State, Animation> m_animation;
	unsigned int m_timer;
	unsigned int m_speed;
	int m_step;
	bool m_dead;
};


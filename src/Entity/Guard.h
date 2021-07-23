#pragma once
#include <vector>
#include <algorithm>
#include <random>

#include "Framework.h"
#include "Actor.h"
#include "Gold.h"

class Guard
	: public Actor
{
public:
	enum class Auto
	{
		RIGHT,
		LEFT,
		LADDER,
		COUNT
	};

public:
	Guard();

public:
	virtual void CheckGoldCollision(std::vector<Gold>& gold) override;

	void Update(const LevelContainer& level, const Point2d& player_pos, std::vector<Gold>& gold);

private:
	void CheckDeadlyCollision(const LevelContainer& level, std::vector<Gold>& gold);
	void Spawn(const LevelContainer& level);
	void DropGold(std::vector<Gold>& gold);
	void UpdateAI(const LevelContainer& level, const Point2d& player_pos);

private:
	unsigned int m_timer;
	unsigned int m_spawn_rate;
	bool m_collected_gold;
	bool m_spawn;
	bool m_stuck;
	Gold m_copy_gold;
	Auto m_state;
	unsigned int m_state_timer;
	unsigned int m_state_delay;

    std::mt19937 m_random_engine;
    std::uniform_int_distribution<int> m_dist;
};


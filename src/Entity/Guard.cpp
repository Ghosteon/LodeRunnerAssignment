#include "Guard.h"

Guard::Guard()
	: m_timer(getTickCount()),
	m_spawn_rate(5000),
	m_collected_gold(false),
	m_spawn(false),
	m_stuck(false),
	m_copy_gold(Point2d(0, 0)),
	m_state(Auto::RIGHT),
	m_state_timer(getTickCount()),
	m_state_delay(3000),
	m_random_engine(std::random_device{}()),
	m_dist(0, (int)Auto::COUNT - 1)
{
}

void Guard::CheckGoldCollision(std::vector<Gold>& gold)
{
	if (gold.size() > 0 && !m_collected_gold)
	{
		auto it = std::find_if(gold.begin(), gold.end(), [this](Gold& g)
		{
			return g.GetPosX() == GetPosX() && g.GetPosY() == GetPosY();
		});
		if (it != gold.end())
		{
			m_copy_gold = *it;
			m_collected_gold = true;
			gold.erase(it);
		}
	}
}

void Guard::Update(const LevelContainer& level, const Point2d& player_pos, std::vector<Gold>& gold)
{
	UpdateAI(level, player_pos);
	CheckGoldCollision(gold);
	CheckDeadlyCollision(level, gold);
	Spawn(level);
}

void Guard::CheckDeadlyCollision(const LevelContainer& level, std::vector<Gold>& gold)
{
	if ((CheckRight(level) == BlockType::BRICK ||
		CheckRight(level) == BlockType::UNBREAKABLE) &&
		(CheckLeft(level) == BlockType::BRICK ||
		CheckLeft(level) == BlockType::UNBREAKABLE))
	{
		DropGold(gold);
		m_spawn = true;
		m_stuck = true;
	}
}

void Guard::Spawn(const LevelContainer& level)
{
	if (!m_spawn)
	{
		m_timer = getTickCount();
	}
	if (getTickCount() - m_timer >= m_spawn_rate)
	{
		m_spawn = false;
		m_stuck = false;
		SetDead(false);
		Point2d pos = level.GetSpawnPosition()[level.GetSpawnPosition().size() / 2];
		SetPosition(pos * GetHitbox());
		Move(level, FRKey::RIGHT);
	}
}

void Guard::DropGold(std::vector<Gold>& gold)
{
	if (m_collected_gold)
	{
		gold.push_back(m_copy_gold);
		gold.back().SetPosition(Point2d(GetPosX(), GetPosY() - GetHitbox()));
		m_collected_gold = false;
	}
}

// Generates pseudo-random movements,
// would be better to use BFS or A* instead of that
void Guard::UpdateAI(const LevelContainer& level, const Point2d& player_pos)
{
	if (m_stuck)
	{
		IsDying(level);
		return;
	}
	if (GetPosY() == player_pos.y)
	{
		if (GetPosX() < player_pos.x)
		{
			Move(level, FRKey::RIGHT);
		}
		else if (GetPosX() > player_pos.x)
		{
			Move(level, FRKey::LEFT);
		}
	}
	else
	{
		if (GetPosY() == (level.GetWidth() - 1) * GetHitbox())
		{
			m_state = Auto::LEFT;
		}
		else if (GetPosY() == 1)
		{
			m_state = Auto::RIGHT;
		}
		if (m_state == Auto::RIGHT || m_state == Auto::LADDER)
		{
			if ((CheckCurrent(level) == BlockType::LADDER ||
				CheckBottom(level) == BlockType::LADDER) &&
				m_state == Auto::LADDER)
			{
				Move(level, FRKey::UP);
			}
			else
			{
				Move(level, FRKey::RIGHT);
			}
		}
		else if (m_state == Auto::LEFT || m_state == Auto::LADDER)
		{
			if (CheckBottom(level) == BlockType::LADDER && m_state == Auto::LADDER)
			{
				Move(level, FRKey::DOWN);
			}
			else
			{
				Move(level, FRKey::LEFT);
			}
		}
	}
	if (getTickCount() - m_state_timer >= m_state_delay)
	{
		m_state_timer = getTickCount();
		m_state = static_cast<Auto>(m_dist(m_random_engine));
	}
}


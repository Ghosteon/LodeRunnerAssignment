#include "LevelContainer.h"

LevelContainer::LevelContainer()
	: m_sprite_size(0),
	m_player_start_position {0, 0},
	m_width(0),
	m_height(0),
	m_event_block(BlockType::EMPTY),
	m_event_complete(false)
{
}

LevelContainer::~LevelContainer()
{
	for (auto& sprite : m_sprite_block)
	{
		destroySprite(sprite.second);
	}
}

void LevelContainer::Load(const std::string& path)
{
	ClearStatus();
	LevelParser parsed_level(path);
	while (!parsed_level.IsParsed())
	{
		auto key_value = parsed_level.GetNextKeyValue();
		SetValue(key_value);
	}
}

void LevelContainer::AddSprite(BlockType block, const char* path)
{
	m_sprite_block.insert({ block, createSprite(path) });
}

void LevelContainer::AddRecoveryFrame(const char* path)
{
	m_brickmanager.AddRecoveryFrame(path);
}

void LevelContainer::AddBreakingFrame(const char* path)
{
	m_brickmanager.AddBreakingFrame(path);
}

BlockType LevelContainer::GetBlock(int x, int y) const
{
	if (std::find(m_trapped_guards.begin(), m_trapped_guards.end(), Point2d(y, x)) != m_trapped_guards.end())
	{
		return BlockType::UNBREAKABLE;
	}
	if ((y >= m_width || x < 0 || x >= m_height || y < 0) ||
		m_brickmanager.Find(Point2d(x, y)))
	{
		return BlockType::EMPTY;
	}
	return m_map[x][y];
}

Sprite* LevelContainer::GetSprite(int x, int y) const
{
	if (m_brickmanager.Find(Point2d(x, y)))
	{
		return m_brickmanager.GetSprite(Point2d(x, y));
	}
	return m_sprite_block.at(GetBlock(x, y));
}

int LevelContainer::GetSpriteSize() const
{
	return m_sprite_size;
}

int LevelContainer::GetWidth() const
{
	return m_width;
}

int LevelContainer::GetHeight() const
{
	return m_height;
}

Point2d LevelContainer::GetStartPosition() const
{
	return { m_player_start_position.x * m_sprite_size, m_player_start_position.y * m_sprite_size };
}

void LevelContainer::SetValue(const std::pair<std::string, std::string>& key_value)
{
	if (key_value.first == "sprite_size")
	{
		m_sprite_size = std::stoi(key_value.second);
	}
	else if (key_value.first == "start_position_x")
	{
		m_player_start_position.x = std::stoi(key_value.second);
	}
	else if (key_value.first == "start_position_y")
	{
		m_player_start_position.y = std::stoi(key_value.second);
	}
	else if (key_value.first == "level_width")
	{
		m_width = std::stoi(key_value.second);
	}
	else if (key_value.first == "level_height")
	{
		m_height = std::stoi(key_value.second);
	}
	else if (key_value.first == "level_event_block")
	{
		m_event_block = DetectBlock(std::stoi(key_value.second));
	}
	else if (key_value.first == "scheme")
	{
		FillMap(key_value.second);
		FillSpawner();
	}
}

std::vector<Point2d> LevelContainer::GetGoldPosition() const
{
	return m_gold_position;
}

std::vector<Point2d> LevelContainer::GetGuardPosition() const
{
	return m_guard_position;
}

std::vector<Point2d> LevelContainer::GetSpawnPosition() const
{
	return m_spawn_position;
}

bool LevelContainer::IsCompleted(const Point2d& pos)
{
	if ((pos.y + m_sprite_size - 1) / m_sprite_size == 0 &&
		m_map[pos.y / m_sprite_size][pos.x / m_sprite_size] == BlockType::LADDER)
	{
		return true;
	}
	return false;
}

void LevelContainer::Update(int collected_gold)
{
	UpdateEvent(collected_gold);
	m_brickmanager.Update();
	m_trapped_guards.clear();
}

void LevelContainer::UpdateBlocks(const Entity* guard)
{
	if (m_brickmanager.Find(Point2d(guard->GetPosY() / 16, guard->GetPosX() / 16)))
	{
		m_trapped_guards.push_back(guard->GetPosition() / 16);
	}
}

void LevelContainer::RemoveBlock(const Point2d& pos)
{
	if (GetBlock(pos.x, pos.y) == BlockType::BRICK)
	{
		m_brickmanager.AddBlock(pos);
	}
}

void LevelContainer::UpdateEvent(int collected_gold)
{
	if (m_event_complete)
	{
		return;
	}
	if (m_gold_position.size() == collected_gold)
	{
		for (auto& row : m_map)
		{
			for (auto& cell : row)
			{
				if (cell == BlockType::EVENT)
				{
					cell = m_event_block;
				}
			}
		}
		m_event_complete = true;
	}
}

void LevelContainer::ClearStatus()
{
	m_gold_position.clear();
	m_guard_position.clear();
	m_spawn_position.clear();
	m_brickmanager.Clear();
	m_event_complete = false;
}

BlockType LevelContainer::DetectBlock(int type)
{
	switch (type)
	{
	case 0:
		return BlockType::EMPTY;
	case 1:
		return BlockType::BRICK;
	case 2:
		return BlockType::LADDER;
	case 3:
		return BlockType::ROPE;
	case 4:
		return BlockType::UNBREAKABLE;
	case 5:
		return BlockType::EVENT;
	case 6:
		return BlockType::GOLD_START;
	case 7:
		return BlockType::GUARD_START;
	}
	return BlockType::EMPTY;
}

bool LevelContainer::IsStartBlock(BlockType block, int i, int j)
{
	switch (block)
	{
	case BlockType::GOLD_START:
		m_gold_position.push_back({ i, j });
		return true;
	case BlockType::GUARD_START:
		m_guard_position.push_back({ i, j });
		return true;
	}
	return false;
}

void LevelContainer::FillMap(const std::string& map)
{
	m_map.resize(m_height);
	for (int i = 0; i < m_height; ++i)
	{
		m_map[i].resize(m_width);
		for (int j = 0; j < m_width; ++j)
		{
			BlockType block = DetectBlock(map[(i * m_width) + j] - '0');
			if (IsStartBlock(block, i, j))
			{
				block = BlockType::EMPTY;
			}
			m_map[i][j] = block;
		}
	}
}

void LevelContainer::FillSpawner()
{
	for (int i = 0; i < (int)m_map[0].size(); ++i)
	{
		if (m_map[0][i] == BlockType::EMPTY)
		{
			m_spawn_position.push_back({ i, 0 });
		}
	}
}


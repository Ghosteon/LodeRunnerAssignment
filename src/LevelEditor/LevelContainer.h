#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

#include "Framework.h"
#include "LevelParser.h"
#include "BrickManager.h"
#include "../Utility/Point2d.h"
#include "../Entity/Entity.h"

enum class BlockType
{
	EMPTY,
	BRICK,
	LADDER,
	ROPE,
	UNBREAKABLE,
	EVENT,
	GOLD_START,
	GUARD_START
};

class LevelContainer
{
public:
	LevelContainer();
	~LevelContainer();

public:
	void Load(const std::string& path);
	void AddSprite(BlockType block, const char* path);
	void AddRecoveryFrame(const char* path);
	void AddBreakingFrame(const char* path);
	BlockType GetBlock(int x, int y) const;
	Sprite* GetSprite(int x, int y) const;
	int GetSpriteSize() const;
	int GetWidth() const;
	int GetHeight() const;
	Point2d GetStartPosition() const;
	std::vector<Point2d> GetGoldPosition() const;
	std::vector<Point2d> GetGuardPosition() const;
	std::vector<Point2d> GetSpawnPosition() const;

	bool IsCompleted(const Point2d& pos);
	void Update(int collected_gold);
	void UpdateBlocks(const Entity* guard);
	void RemoveBlock(const Point2d& pos);

private:
	void UpdateEvent(int collected_gold);
	void ClearStatus();

	void SetValue(const std::pair<std::string, std::string>& key_value);
	BlockType DetectBlock(int type);
	bool IsStartBlock(BlockType block, int i, int j);
	void FillMap(const std::string& map);
	void FillSpawner();

private:
	int m_sprite_size;
	Point2d m_player_start_position;
	std::vector<Point2d> m_gold_position;
	std::vector<Point2d> m_guard_position;
	std::vector<Point2d> m_spawn_position;
	std::vector<Point2d> m_trapped_guards;
	int m_width;
	int m_height;
	BlockType m_event_block;
	std::vector<std::vector<BlockType>> m_map;
	std::unordered_map<BlockType, Sprite*> m_sprite_block;
	BrickManager m_brickmanager;
	bool m_event_complete;
};


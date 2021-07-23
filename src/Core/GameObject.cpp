#include "GameObject.h"

GameObject::GameObject(int width, int height, const char* title)
	: m_max_hp(5),
	m_restart_delay(2000),
	m_window_width(width),
	m_window_height(height),
	m_window_title(title),
	m_sprite_size(0),
	m_window_width_diff(0),
	m_window_height_diff(0),

	m_background(nullptr),
	m_pressed_key(FRKey::COUNT),
	m_timer(0)
{
}

GameObject::~GameObject()
{
	//destroySprite(m_background);
}

void GameObject::LoadLevel()
{
	m_level.Load("levels/level002.dat");
	m_sprite_size = m_level.GetSpriteSize();
	m_window_width_diff = (m_window_width - m_level.GetWidth() * m_sprite_size) / 2;
	m_window_height_diff = (m_window_height - m_level.GetHeight() *
		m_sprite_size) / 2 + (m_sprite_size);
}

void GameObject::InitLevel()
{
	m_background = createSprite("assets/background/black_background.jpg");

	m_level.AddSprite(BlockType::EMPTY, "assets/level/blocks/block_empty.png");
	m_level.AddSprite(BlockType::BRICK, "assets/level/blocks/block_brick.png");
	m_level.AddSprite(BlockType::LADDER, "assets/level/blocks/block_ladder.png");
	m_level.AddSprite(BlockType::ROPE, "assets/level/blocks/block_rope.png");
	m_level.AddSprite(BlockType::UNBREAKABLE, "assets/level/blocks/block_unbreakable.png");
	m_level.AddSprite(BlockType::EVENT, "assets/level/blocks/block_empty.png");

	m_level.AddBreakingFrame("assets/level/broken_brick/broken_brick_1.png");
	m_level.AddBreakingFrame("assets/level/broken_brick/broken_brick_2.png");
	m_level.AddBreakingFrame("assets/level/broken_brick/broken_brick_3.png");
	m_level.AddBreakingFrame("assets/level/broken_brick/broken_brick_4.png");
	m_level.AddBreakingFrame("assets/level/broken_brick/broken_brick_5.png");
	m_level.AddBreakingFrame("assets/level/broken_brick/broken_brick_6.png");

	m_level.AddRecoveryFrame("assets/level/recovered_brick/recovered_brick_1.png");
	m_level.AddRecoveryFrame("assets/level/recovered_brick/recovered_brick_2.png");
	m_level.AddRecoveryFrame("assets/level/recovered_brick/recovered_brick_3.png");
	m_level.AddRecoveryFrame("assets/level/recovered_brick/recovered_brick_4.png");
	m_level.AddRecoveryFrame("assets/level/recovered_brick/recovered_brick_5.png");
}

void GameObject::InitUI()
{
	m_ui.SetHP(m_max_hp);
	m_ui.AddAnimationFrame("assets/ui/heart/heart_1.png");
	m_ui.AddAnimationFrame("assets/ui/heart/heart_2.png");
}

void GameObject::InitGold()
{
	m_gold.clear();
	for (const auto& gold : m_level.GetGoldPosition())
	{
		m_gold.push_back(Gold(Point2d(gold.y * m_level.GetSpriteSize(), gold.x * m_level.GetSpriteSize())));
		m_gold.back().AddAnimationFrame("assets/gold/gold1.png");
		m_gold.back().AddAnimationFrame("assets/gold/gold2.png");
		m_gold.back().AddAnimationFrame("assets/gold/gold3.png");
		m_gold.back().AddAnimationFrame("assets/gold/gold2.png");
	}
}

void GameObject::InitGuard()
{
	m_guard.clear();
	for (const auto& guard : m_level.GetGuardPosition())
	{
		m_guard.push_back(Guard());
		m_guard.back().SetPosition(Point2d(guard.y, guard.x) * m_sprite_size);
		m_guard.back().SetSpeed(500);
		m_guard.back().SetMaxWidth(m_level.GetWidth() * m_sprite_size - m_sprite_size);
		m_guard.back().SetMaxHeight(m_level.GetHeight() * (m_sprite_size - 1));
		m_guard.back().SetHitbox(m_level.GetSpriteSize());
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/guard/walking_right/walking_right_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/guard/walking_right/walking_right_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/guard/walking_right/walking_right_3.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/guard/walking_right/walking_right_4.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/guard/walking_left/walking_left_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/guard/walking_left/walking_left_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/guard/walking_left/walking_left_3.png");
		m_guard.back().AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/guard/walking_left/walking_left_4.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/guard/rope_right/rope_right_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/guard/rope_right/rope_right_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/guard/rope_right/rope_right_3.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/guard/rope_right/rope_right_4.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/guard/rope_left/rope_left_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/guard/rope_left/rope_left_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/guard/rope_left/rope_left_3.png");
		m_guard.back().AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/guard/rope_left/rope_left_4.png");
		m_guard.back().AddAnimationFrame(Actor::State::ON_LADDER, "assets/guard/on_ladder/on_ladder_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::ON_LADDER, "assets/guard/on_ladder/on_ladder_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::ON_LADDER, "assets/guard/on_ladder/on_ladder_3.png");
		m_guard.back().AddAnimationFrame(Actor::State::ON_LADDER, "assets/guard/on_ladder/on_ladder_4.png");
		m_guard.back().AddAnimationFrame(Actor::State::FALLING, "assets/guard/falling/falling_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::FALLING, "assets/guard/falling/falling_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::DYING, "assets/guard/dying/dying_1.png");
		m_guard.back().AddAnimationFrame(Actor::State::DYING, "assets/guard/dying/dying_2.png");
		m_guard.back().AddAnimationFrame(Actor::State::DYING, "assets/guard/dying/dying_3.png");
		m_guard.back().AddAnimationFrame(Actor::State::DYING, "assets/guard/dying/dying_4.png");
		m_guard.back().AddAnimationFrame(Actor::State::DYING, "assets/guard/dying/dying_5.png");
	}
}

void GameObject::InitPlayer()
{
	Player player;
	player.SetPosition(m_level.GetStartPosition());
	player.SetMaxWidth(m_level.GetWidth() * m_sprite_size - m_sprite_size);
	player.SetMaxHeight(m_level.GetHeight() * (m_sprite_size - 1));
	player.SetHitbox(m_level.GetSpriteSize());

	player.AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/player/walking_right/walking_right_1.png");
	player.AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/player/walking_right/walking_right_2.png");
	player.AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/player/walking_right/walking_right_3.png");
	player.AddAnimationFrame(Actor::State::WALKING_RIGHT, "assets/player/walking_right/walking_right_4.png");
	player.AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/player/walking_left/walking_left_1.png");
	player.AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/player/walking_left/walking_left_2.png");
	player.AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/player/walking_left/walking_left_3.png");
	player.AddAnimationFrame(Actor::State::WALKING_LEFT, "assets/player/walking_left/walking_left_4.png");
	player.AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/player/rope_right/rope_right_1.png");
	player.AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/player/rope_right/rope_right_2.png");
	player.AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/player/rope_right/rope_right_3.png");
	player.AddAnimationFrame(Actor::State::ROPE_RIGHT, "assets/player/rope_right/rope_right_4.png");
	player.AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/player/rope_left/rope_left_1.png");
	player.AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/player/rope_left/rope_left_2.png");
	player.AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/player/rope_left/rope_left_3.png");
	player.AddAnimationFrame(Actor::State::ROPE_LEFT, "assets/player/rope_left/rope_left_4.png");
	player.AddAnimationFrame(Actor::State::ON_LADDER, "assets/player/on_ladder/on_ladder_1.png");
	player.AddAnimationFrame(Actor::State::ON_LADDER, "assets/player/on_ladder/on_ladder_2.png");
	player.AddAnimationFrame(Actor::State::ON_LADDER, "assets/player/on_ladder/on_ladder_3.png");
	player.AddAnimationFrame(Actor::State::ON_LADDER, "assets/player/on_ladder/on_ladder_4.png");
	player.AddAnimationFrame(Actor::State::FALLING, "assets/player/falling/falling_1.png");
	player.AddAnimationFrame(Actor::State::FALLING, "assets/player/falling/falling_2.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_1.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_2.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_3.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_4.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_5.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_6.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_7.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_8.png");
	player.AddAnimationFrame(Actor::State::DYING, "assets/player/dying/dying_9.png");
	m_player = player;
}

void GameObject::ResetLevel()
{
	LoadLevel();
	InitPlayer();
	InitGold();
	InitGuard();
}

void GameObject::CheckReset()
{
	bool completed = m_level.IsCompleted(m_player.GetPosition());
	if (m_player.IsDead() || completed)
	{
		m_player.IsDying(m_level);
		m_ui.Update();
		if (getTickCount() - m_timer >= m_restart_delay)
		{
			if (completed)
			{
				m_ui.SetHP(m_ui.GetHP() + 1);
			}
			else
			{
				m_ui.SetHP(m_ui.GetHP() - 1);
				if (m_ui.GetHP() <= 0)
				{
					Close();
				}
			}
			ResetLevel();
		}
	}
	else
	{
		m_timer = getTickCount();
	}
}

void GameObject::DrawBackground(Sprite* sprite)
{
	drawSprite(sprite, 0, 0);
}

void GameObject::DrawLevel(const LevelContainer& level)
{
	for (int i = 0; i < level.GetHeight(); ++i)
	{
		for (int j = 0; j < level.GetWidth(); ++j)
		{
			drawSprite(
				level.GetSprite(i, j), 
				j * m_sprite_size + m_window_width_diff,
				i * m_sprite_size + m_window_height_diff
			);
		}
	}
}

void GameObject::DrawEntity(Entity* entity)
{
	drawSprite(entity->GetSprite(),
		entity->GetPosX() + m_window_width_diff,
		entity->GetPosY() + m_window_height_diff
	);
}

void GameObject::DrawUI(const UIComponent& ui)
{
	for (int i = 0; i < ui.GetHP(); ++i)
	{
		drawSprite(ui.GetSprite(),
			m_window_width_diff + (i * (m_sprite_size + m_sprite_size / 4)),
			m_window_height_diff - (m_sprite_size / 2 + m_sprite_size)
		);
	}
}

void GameObject::PreInit(int& width, int& height, bool& fullscreen)
{
	width = m_window_width;
	height = m_window_height;
	fullscreen = false;
}

bool GameObject::Init()
{
	ResetLevel();
	InitLevel();
	InitUI();
	return true;
}

void GameObject::Close()
{
	std::exit(1);
}

bool GameObject::Tick()
{
	CheckReset();
	m_level.Update(m_player.GetCollectedGold());

	DrawBackground(m_background);
	DrawLevel(m_level);
	for (auto& gold : m_gold)
	{
		gold.Update();
		DrawEntity(&gold);
	}
	if (!m_level.IsCompleted(m_player.GetPosition()) && !m_player.IsDead())
	{
		for (auto& guard : m_guard)
		{
			m_level.UpdateBlocks(&guard);
		}
		m_player.Move(m_level, m_pressed_key);
		m_player.CheckGoldCollision(m_gold);
		m_player.CheckGuardCollision(m_guard);
		for (auto& guard : m_guard)
		{
			guard.Update(m_level, m_player.GetPosition(), m_gold);
		}
		m_player.CheckGuardCollision(m_guard);
	}
	for (auto& guard : m_guard)
	{
		DrawEntity(&guard);
	}
	DrawEntity(&m_player);
	DrawUI(m_ui);

	return false;
}

void GameObject::onMouseMove(int x, int y, int xrelative, int yrelative)
{
}

void GameObject::onMouseButtonClick(FRMouseButton button, bool isReleased)
{
	if (isReleased)
	{
		m_player.Dig(m_level, button);
	}
}

void GameObject::onKeyPressed(FRKey k)
{
	m_pressed_key = k;
}

void GameObject::onKeyReleased(FRKey k)
{
	m_pressed_key = FRKey::COUNT;
}

const char* GameObject::GetTitle()
{
	return m_window_title;
}


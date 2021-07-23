#pragma once
#include "Framework.h"
#include "../LevelEditor/LevelContainer.h"
#include "../Entity/Gold.h"
#include "../Entity/Player.h"
#include "../Entity/Guard.h"
#include "UIComponent.h"

class GameObject
	: public Framework
{
public:
	GameObject(int width, int height, const char* title);
	virtual ~GameObject();

private:
	void LoadLevel();
	void InitLevel();
	void InitUI();
	void InitGold();
	void InitGuard();
	void InitPlayer();
	void ResetLevel();
	void CheckReset();

private:
	void DrawBackground(Sprite* sprite);
	void DrawLevel(const LevelContainer& level);
	void DrawEntity(Entity* entity);
	void DrawUI(const UIComponent& ui);

private:
	LevelContainer m_level;
	int m_sprite_size;
	int m_window_width_diff;
	int m_window_height_diff;
	UIComponent m_ui;
	int m_max_hp;

	std::vector<Gold> m_gold;
	std::vector<Guard> m_guard;
	Player m_player;
	unsigned int m_restart_delay;

private:
	const int m_window_width;
	const int m_window_height;
	const char* m_window_title;
	Sprite* m_background;
	FRKey m_pressed_key;
	int m_timer;

public:
	virtual void PreInit(int& width, int& height, bool& fullscreen);
	virtual bool Init();
	virtual void Close();
	virtual bool Tick();
	virtual void onMouseMove(int x, int y, int xrelative, int yrelative);
	virtual void onMouseButtonClick(FRMouseButton button, bool isReleased);
	virtual void onKeyPressed(FRKey k);
	virtual void onKeyReleased(FRKey k);
	virtual const char* GetTitle() override;
};


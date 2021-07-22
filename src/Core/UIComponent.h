#pragma once
#include <vector>

#include "../Utility/Animation.h"

class UIComponent
{
public:
	UIComponent();

public:
	void Update();

	Sprite* GetSprite() const;
	void SetHP(int health);
	void AddAnimationFrame(const char* path);
	int GetHP() const;

private:
	int m_health_point;
	int m_sprite_size;
	Animation m_heart;
};


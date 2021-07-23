#pragma once
#include "Framework.h"
#include "Entity.h"
#include "../Utility/Animation.h"

class Gold
	: public Entity
{
public:
	Gold(const Point2d& pos);

public:
	virtual Sprite* GetSprite() const override;

	void AddAnimationFrame(const char* path);
	void Update();

private:
	Animation m_animation;
};


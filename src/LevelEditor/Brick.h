#pragma once
#include "Framework.h"
#include "../Utility/Animation.h"
#include "../Utility/Point2d.h"

struct Brick
{
public:
	enum class State
	{
		DESTROYING,
		HOLDING,
		RECOVERING,
		DONE
	};

public:
	Brick(Animation start, Animation end);

public:
	void Update();
	bool IsFinished();
	Sprite* GetSprite() const;

private:
	unsigned int m_timer;
	unsigned int m_delay_empty;
	Animation m_start;
	Animation m_end;
	State m_state;
};


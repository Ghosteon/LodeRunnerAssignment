#pragma once
#include <vector>

#include "Framework.h"

class Animation
{
public:
	Animation(unsigned int animation_speed = 0);
	~Animation();

public:
	void AddFrame(const char* path);
	Sprite* GetCurrentFrame() const;
	std::size_t GetCurrentStage() const;
	std::size_t GetMaxStage() const;
	void PlayAnimation();
	void ResetStage();

private:
	bool IsNextFrameReady();
	void Update();

private:
	std::vector<Sprite*> m_framelist;
	std::size_t m_current_stage;
	unsigned int m_timer;
	unsigned int m_animation_speed;
};


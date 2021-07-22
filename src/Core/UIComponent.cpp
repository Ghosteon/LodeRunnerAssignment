#include "UIComponent.h"

UIComponent::UIComponent()
	: m_health_point(0),
	m_sprite_size(0),
	m_heart(200)
{
}

void UIComponent::Update()
{
	m_heart.PlayAnimation();
}

Sprite* UIComponent::GetSprite() const
{
	return m_heart.GetCurrentFrame();
}

void UIComponent::SetHP(int health)
{
	m_health_point = health;
}

void UIComponent::AddAnimationFrame(const char* path)
{
	m_heart.AddFrame(path);
}

int UIComponent::GetHP() const
{
	return m_health_point;
}


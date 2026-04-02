#include "pch.h"
#include "UISprintBar.h"
#include "constants.h"

#include "UIObject.h"

void UISprintBar::OnInit()
{
	SetBehavior();

	XMFLOAT2 w = WINDOW->GetSize(true);

	mp_sprintBar = GetScene()->CreateGameObject<UIObject>();
	{
		//mp_sprintBar->CreateSprite({ w.x * 0.15f, w.y * 0.9f }, { w.x * SPRINT_BAR_RATIO_X, 1.f, 0.f }, -1);
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 100,23 }, { 1.f,1.f,1.f,1.f });
		spriteComp.mp_sprite->SetDrawLayer(5);

		mp_sprintBar->AddComponent(spriteComp);
		mp_sprintBar->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.15f, WINDOW->m_clientHeight * 0.9f, 0 });
		mp_sprintBar->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RATIO_X, 1.f, 0.f });
	}

	mp_sprintBarRect = GetScene()->CreateGameObject<UIObject>();
	{
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 100,50 }, { 1.f,1.f,1.f,1.f });
		spriteComp.mp_sprite->SetTexture((int)TagTexture::_SprintBar);
		spriteComp.mp_sprite->SetDrawLayer(5);

		mp_sprintBarRect->AddComponent(spriteComp);
		mp_sprintBarRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.15f, WINDOW->m_clientHeight * 0.9f, 0 });
		mp_sprintBarRect->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RECT_RATIO_X, 1.f, 0.f });
	}
}

void UISprintBar::OnStart()
{
	mp_sprintBarRect->mp_transform->SetWorldPosition({ RENDER_MANAGER->GetWindow()->m_clientWidth * 0.15f, RENDER_MANAGER->GetWindow()->m_clientHeight * 0.92f, 0 });
	mp_sprintBarRect->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RECT_RATIO_X, 1.f, 0.f });
}

void UISprintBar::OnUpdate()
{
	mp_sprintBarRect->mp_transform->SetWorldPosition({ RENDER_MANAGER->GetWindow()->m_clientWidth * 0.15f, RENDER_MANAGER->GetWindow()->m_clientHeight * 0.92f, 0 });
	mp_sprintBarRect->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RECT_RATIO_X, 1.f, 0.f });
}

void UISprintBar::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void UISprintBar::Increase(float currentSprintLimit)
{
	float sprintRatio = currentSprintLimit / PLAYER_RUN_LIMIT;
	float maxScaleX = WINDOW->m_clientWidth * SPRINT_BAR_RATIO_X;
	float currentScaleX = maxScaleX * sprintRatio;
	mp_sprintBar->mp_transform->SetWorldScale({ currentScaleX, 1.f, 0.f });
	float scaleLost = maxScaleX - currentScaleX;
	float basePositionX = WINDOW->m_clientWidth * 0.15f;
	float newPosX = basePositionX - (scaleLost * 100.f / 2.0f);
	mp_sprintBar->mp_transform->SetWorldPosition({ newPosX, WINDOW->m_clientHeight * 0.92f, 0 });
}

void UISprintBar::Decrease(float currentSprintLimit)
{
	float sprintRatio = currentSprintLimit / PLAYER_RUN_LIMIT;
	float maxScaleX = WINDOW->m_clientWidth * SPRINT_BAR_RATIO_X;
	float currentScaleX = maxScaleX * sprintRatio;
	mp_sprintBar->mp_transform->SetWorldScale({ currentScaleX, 1.f, 0.f });
	float scaleLost = maxScaleX - currentScaleX;
	float basePositionX = WINDOW->m_clientWidth * 0.15f;
	float newPosX = basePositionX - (scaleLost * 100.f / 2.0f);
	mp_sprintBar->mp_transform->SetWorldPosition({ newPosX, WINDOW->m_clientHeight * 0.92f, 0 });
}

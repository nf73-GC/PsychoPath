#include "pch.h"
#include "UIBatteryCharge.h"

void UIBatteryCharge::OnInit()
{
	SetBehavior();

	m_basePosX = WINDOW->m_clientWidth * 0.065f;
	
	mp_batteryChargeRect = GetScene()->CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 150,75 }, { 1.f,1.f,1.f,0.85f });
		spriteComp.mp_sprite->SetTexture((int)TagTexture::_BatteryCharge);
		mp_batteryChargeRect->AddComponent(spriteComp);
		mp_batteryChargeRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.075f, WINDOW->m_clientHeight * 0.825f, 0 });
		spriteComp.mp_sprite->SetDrawLayer(5);
	}

	mp_batteryCharge = GetScene()->CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 100,50 }, { 1.f,1.f,1.f,1.f });
		mp_batteryCharge->AddComponent(spriteComp);
		mp_batteryCharge->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.065f, WINDOW->m_clientHeight * 0.825f, 0 });
		spriteComp.mp_sprite->SetDrawLayer(5);
	}

	
}

void UIBatteryCharge::OnStart()
{
	mp_batteryChargeRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.075f, WINDOW->m_clientHeight * 0.825f, 0 });
	mp_batteryCharge->mp_transform->SetWorldPosition({ m_basePosX, WINDOW->m_clientHeight * 0.825f, 0 });
}

void UIBatteryCharge::OnUpdate()
{
	if (Input::IsKeyDown('N'))
	{
		
		SpriteRendererComponent spriteComp = mp_batteryChargeRect->GetComponent<SpriteRendererComponent>();
		
	}
	mp_batteryChargeRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.07f, WINDOW->m_clientHeight * 0.825f, 0 });
}

void UIBatteryCharge::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void UIBatteryCharge::UpdateBatteryCharge(float currentCharge, float maxCharge)
{
	float percentRemaining = (currentCharge / maxCharge) * 100.f;
	if (percentRemaining <= m_percent && m_percent >= 0)
	{
		m_percent -= 10.f;
		float newScaleX = m_percent / 100.f;
		mp_batteryCharge->mp_transform->SetWorldScale({ newScaleX, 1.f, 1.f });
		float baseWidth = 100.0f;
		float offset = (baseWidth * (1.f - newScaleX)) * 0.5f;
		float startPosX = WINDOW->m_clientWidth * 0.065f;
		float newPosX = (startPosX - offset);
		mp_batteryCharge->mp_transform->SetWorldPosition({ newPosX, WINDOW->m_clientHeight * 0.825f, 0 });
	}

}

void UIBatteryCharge::ResetUI()
{
	m_percent = 90.f;
	mp_batteryCharge->mp_transform->SetWorldScale({ 1.f, 1.f, 1.f });
	mp_batteryCharge->mp_transform->SetWorldPosition({ m_basePosX, WINDOW->m_clientHeight * 0.825f, 0 });
}

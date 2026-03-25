#include "pch.h"
#include "UIBatteryCharge.h"

void UIBatteryCharge::OnInit()
{
	SetBehavior();
	mp_batteryCharge = GetScene()->CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 300,158 }, { 1.f,1.f,1.f,1.f });
		spriteComp.mp_sprite->SetTexture((int)TagTexture::_BatteryCharge00);
		mp_batteryCharge->AddComponent(spriteComp);
		mp_batteryCharge->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.9f, WINDOW->m_clientHeight * 0.1f, 0 });
	}
}

void UIBatteryCharge::OnStart()
{
}

void UIBatteryCharge::OnUpdate()
{
	if (Input::IsKeyDown('N'))
	{
		
		SpriteRendererComponent spriteComp = mp_batteryCharge->GetComponent<SpriteRendererComponent>();
		spriteComp.mp_sprite->SetTexture(m_countBatteryCharge);
		m_countBatteryCharge++;
		if (m_countBatteryCharge >= 20)
			m_countBatteryCharge = 20;
		
	}
}

void UIBatteryCharge::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void UIBatteryCharge::UpdateBatteryCharge(float currentCharge, float maxCharge)
{
	float purcentRemaining = (currentCharge / maxCharge) * 100.f;
	if (purcentRemaining <= m_purcent)
	{
		SpriteRendererComponent spriteComp = mp_batteryCharge->GetComponent<SpriteRendererComponent>();
		spriteComp.mp_sprite->SetTexture(m_countBatteryCharge);
		m_purcent -= 10;
		m_countBatteryCharge++;
		if (m_countBatteryCharge >= 20)
			m_countBatteryCharge = 20;
	}
}

void UIBatteryCharge::ResetUI()
{
	m_purcent = 90;
	m_countBatteryCharge = 10;
	SpriteRendererComponent spriteComp = mp_batteryCharge->GetComponent<SpriteRendererComponent>();
	spriteComp.mp_sprite->SetTexture(m_countBatteryCharge);
	m_countBatteryCharge++;
}

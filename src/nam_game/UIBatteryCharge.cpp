#include "pch.h"
#include "UIBatteryCharge.h"

#include "UIObject.h"

void UIBatteryCharge::OnInit()
{
	SetBehavior();

	XMFLOAT2 winStartSize = WINDOW->GetSize(true);
	m_uiPos = { winStartSize.x - 125.f, winStartSize.y - 75.f };

	m_basePosX = WINDOW->m_clientWidth * 0.065f;
	
	mp_batterySprite = GetScene()->CreateGameObject<UIObject>();
	{
		mp_batterySprite->CreateSprite({ 0, 0 }, { m_batterySize.x * 1.4f, m_batterySize.y * 1.8f }, { 1, 1, 1, 1 }, (int)TagTexture::_BatteryCharge);
		mp_batterySprite->mp_sprite->SetDrawLayer(5);
	}

	mp_batteryCharge = GetScene()->CreateGameObject<UIObject>();
	{
		mp_batteryCharge->CreateSprite({ 0, 0 }, m_batterySize, {1, 1, 1, 1}, - 1);
		mp_batteryCharge->mp_sprite->SetDrawLayer(5);
	}
}

void UIBatteryCharge::OnStart()
{
	ResetUI();
}

void UIBatteryCharge::OnUpdate()
{
}

void UIBatteryCharge::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void UIBatteryCharge::UpdateBatteryCharge(float currentCharge, float maxCharge)
{
	XMFLOAT2 winStartSize = WINDOW->GetSize(true);

	float percentRemaining = (currentCharge / maxCharge) * 100.f;
	if (percentRemaining <= m_percent && m_percent >= 0)
	{
		float newScaleX = m_percent / 100.f;
		mp_batteryCharge->SetUiScale({m_batterySize.x * newScaleX, m_batterySize.y});
		float offset = (m_batterySize.x * (1.f - newScaleX));
		float newPosX = (m_uiPos.x - offset * 0.5f);

		mp_batteryCharge->SetUiPosition({ newPosX, m_uiPos.y});
		m_percent -= 10.f;
	}
}

void UIBatteryCharge::ResetUI()
{
	XMFLOAT2 winStartSize = WINDOW->GetSize(true);

	m_percent = 100.f;
	mp_batteryCharge->SetUiScale(m_batterySize);
	mp_batterySprite->SetUiPosition({ m_uiPos.x + 5.f, m_uiPos.y });
	mp_batteryCharge->SetUiPosition(m_uiPos);
}

void UIBatteryCharge::SetActiveUI(bool state)
{
	mp_batterySprite->SetActive(state);
	mp_batteryCharge->SetActive(state);
}
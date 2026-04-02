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
		spriteComp.mp_sprite->SetDrawLayer(5);
		mp_batteryCharge->mp_transform->SetWorldPosition({ m_basePosX, WINDOW->m_clientHeight * 0.825f, 0 });
	}
	m_batteryCount = 0;

	mp_batteryCountText = GetScene()->CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* t = textComp.CreateTextInstance();
		t->SetDatas({ 32.f,32.f }, { 1.f,1.f,1.f,1.f });
		std::string txt = std::to_string(m_batteryCount);
		t->SetText(txt);
		t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		mp_batteryCountText->AddComponent(textComp);
		mp_batteryCountText->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.065f, WINDOW->m_clientHeight * 0.75f, 0 });
	}
	
}

void UIBatteryCharge::OnStart()
{
	mp_batteryChargeRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.075f, WINDOW->m_clientHeight * 0.825f, 0 });
	mp_batteryCharge->mp_transform->SetWorldPosition({ m_basePosX, WINDOW->m_clientHeight * 0.825f, 0 });
	mp_batteryCountText->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.06f, WINDOW->m_clientHeight * 0.75f, 0 });
}

void UIBatteryCharge::OnUpdate()
{
	if (Input::IsKeyDown('N'))
	{
		
		SpriteRendererComponent spriteComp = mp_batteryChargeRect->GetComponent<SpriteRendererComponent>();
		
	}
	mp_batteryChargeRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.07f, WINDOW->m_clientHeight * 0.825f, 0 });

	Player* player = (Player*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);
	m_batteryCount = player->GetBatteryCount();

	Text* t = mp_batteryCountText->GetComponent<TextRendererComponent>().mp_text;
	std::string txt = std::to_string(m_batteryCount);
	t->SetText(txt);
	mp_batteryCountText->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.06f, WINDOW->m_clientHeight * 0.75f, 0 });
}

void UIBatteryCharge::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void UIBatteryCharge::UpdateBatteryCharge(float currentCharge, float maxCharge)
{
	float percentRemaining = (currentCharge / maxCharge);
	if (percentRemaining <= m_batteryremaining && m_percent > 0)
	{
		m_batteryremaining -= 0.1f;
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
	m_batteryremaining = 0.9f;
	m_percent = 100.f;
	mp_batteryCharge->mp_transform->SetWorldScale({ 1.f, 1.f, 1.f });
	mp_batteryCharge->mp_transform->SetWorldPosition({ m_basePosX, WINDOW->m_clientHeight * 0.825f, 0 });
}

#include "pch.h"
#include "InventoryScene.h"

void InventoryScene::Init()
{
	LoadTextures();

	mp_menu = CreateGameObject<GameObject>();
	SpriteRendererComponent spriteComp;

	Sprite* s = spriteComp.CreateSpriteInstance();
	s->SetTexture((int)TagTexture::_Inventory);
	m_windowSize = { (float)APP->GetWindow().m_clientWidth ,(float)APP->GetWindow().m_clientHeight };

	s->BuildRect({ m_windowSize.x* 0.75f,m_windowSize.y * 0.75f }, XMFLOAT4{ 1,1,1,1 });
	s->SetToDynamic(4, 6);
	mp_menu->AddComponent(spriteComp);
	mp_menu->mp_transform->SetWorldPosition({ m_windowSize.x *0.5f ,m_windowSize.y * 0.5f,0 });

}

void InventoryScene::Start()
{
}

void InventoryScene::Update()
{
	UpdateWindowScreen();
}

void InventoryScene::End()
{
}

void InventoryScene::LoadTextures()
{
	APP->LoadTexture(L"../../res/Textures/UI/inventoryUI.dds", (int)TagTexture::_Inventory, false);
}

void InventoryScene::UpdateWindowScreen()
{
	if ((int)m_windowSize.x == (int)APP->GetWindow().m_clientWidth && (int)m_windowSize.y == (int)APP->GetWindow().m_clientHeight)
		return;

	m_windowSize = { (float)APP->GetWindow().m_clientWidth ,(float)APP->GetWindow().m_clientHeight };
	mp_menu->GetComponent<SpriteRendererComponent>().mp_sprite->BuildRect({ m_windowSize.x * 0.75f,m_windowSize.y * 0.75f }, XMFLOAT4{ 1,1,1,1 }, true);
	mp_menu->mp_transform->SetWorldPosition({ m_windowSize.x * 0.5f ,m_windowSize.y * 0.5f,0 });
}

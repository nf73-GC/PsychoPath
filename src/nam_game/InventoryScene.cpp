#include "pch.h"
#include "InventoryScene.h"

void InventoryScene::Init()
{
	LoadTextures();

	mp_menu = CreateGameObject<GameObject>();
	SpriteRendererComponent spriteComp;

	Sprite* s = spriteComp.CreateSpriteInstance();
	s->SetTexture((int)TagTexture::_Inventory);
	float width = APP->GetWindow().m_clientWidth ;
	float height = APP->GetWindow().m_clientHeight ;

	s->BuildRect({ width,height }, XMFLOAT4{ 1,1,1,1 });
	mp_menu->AddComponent(spriteComp);

	mp_menu->mp_transform->SetWorldPosition({ width *0.5f ,height * 0.5f ,0 });

}

void InventoryScene::Start()
{
}

void InventoryScene::Update()
{
}

void InventoryScene::End()
{
}

void InventoryScene::LoadTextures()
{
	APP->LoadTexture(L"../../res/Textures/UI/inventoryUI.dds", (int)TagTexture::_Inventory, false);
}
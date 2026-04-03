#include "pch.h"
#include "InteractComponent.h"
#include "InventoryScene.h"

namespace nam
{

	void InteractComponent::InitInteract(InteractionType interaction)
	{
		m_interaction = interaction;
	}

	void InteractComponent::ActivateInteraction(u32 id)
	{
		switch (m_interaction)
		{
		case InteractionType::Inventory:
		{
			GameObject* g = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(id);
			InventoryScene* scene = (InventoryScene*)SCENE_MANAGER.GetScene((int)TagScene::_Inventory);
			scene->AddItems(g->m_name);
			g->SetActive(false);
			break;
		}
	
		case InteractionType::Locker:
		{
			XMFLOAT3 lockerPos = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(id)->mp_transform->GetWorldPosition();
			Player* player = (Player*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);
			player->SwitchHideState();
			player->mp_transform->SetWorldPosition(lockerPos);
			Flashlight* flashlight = (Flashlight*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Flashlight);
			flashlight->SetFlashLightOff();
			break;
		}
		case InteractionType::Battery:
		{
			SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(id)->SetActive(false);
			Player* player = (Player*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);
			player->IncreaseBatteryCount();
		
			break;
		}
		default:
			break;
		}
	}
}

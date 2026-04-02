#include "pch.h"
#include "InteractComponent.h"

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
			m_inventoryInteraction = true;
			m_isPlayerInteract = true;
			break;
	
		case InteractionType::Locker:
		{
			m_isPlayerInteract = true;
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
			m_isPlayerInteract = true;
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

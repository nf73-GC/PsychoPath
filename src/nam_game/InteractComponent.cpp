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
		{
			m_isPlayerInteract = true;
			break;
		}
		case InteractionType::Locker:
		{
			std::cout << "INTERACTION : <LOCKER>" << std::endl;
			XMFLOAT3 lockerPos = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(id)->mp_transform->GetWorldPosition();
			Player* player = (Player*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);
			player->SwitchHideState();
			player->mp_transform->SetWorldPosition(lockerPos);
			m_isPlayerInteract = true;
			break;
		}
		case InteractionType::Battery:
		{
			std::cout << "INTERACTION : <BATTERY>" << std::endl;
			SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(id)->SetActive(false);
			Player* player = (Player*)SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);
			m_isPlayerInteract = true;
			player->IncreaseBatteryCount();
			break;
		}
			

		default:
			break;
		}
	}
}

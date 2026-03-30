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
			m_isPlayerInteract = true;
			break;
		}
			

		default:
			break;
		}
	}
}

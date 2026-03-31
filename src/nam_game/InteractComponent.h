#pragma once

namespace nam 
{
	enum class InteractionType
	{
		Inventory,
		count,
	};
	struct InteractComponent
	{

		InteractionType m_interaction;

		bool m_isPlayerInteract = false;
		
		void InitInteract(InteractionType interaction);
		void ActivateInteraction(u32 id);

		//void GoToInventory()
	};
}


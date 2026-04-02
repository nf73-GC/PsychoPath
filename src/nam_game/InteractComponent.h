#pragma once
#include <functional>

namespace nam 
{
	enum class InteractionType
	{
		Inventory,
		count,
		Locker,
		Battery
	};

	struct InteractComponent
	{
		InteractionType m_interaction;

		bool m_inventoryInteraction = false;
		
		void InitInteract(InteractionType interaction);
		void ActivateInteraction(u32 id);
		
		//[mettre l'instance pointeur de l'objet](){ //TODO };
		std::function<void()> OnTrigger = nullptr;

		//void GoToInventory()
	};
}


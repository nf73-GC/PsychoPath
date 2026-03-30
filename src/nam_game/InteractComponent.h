#pragma once
namespace nam 
{
	struct InteractComponent
	{

		GameObject* mp_text;

		bool m_isRayCastDetect = false;
		bool m_isPlayerInteract = false;
		
		void InitInteract();
		void ActivateInteractVisual();
		//void GoToInventory()
	};
}


#pragma once
#include "ISystem.h"

namespace nam
{
	class InteractorSystem : public ISystem
	{
		bool m_objectDetected;
		GameObject* mp_text;



	public:
		void InitTextInteract();
		void SetPositiontoInteract(TransformComponent& tc);
		void Update(Ecs& ecs) override;
		bool IsInTheDetectionCone(u32 e ,TransformComponent& tc);
	};
}


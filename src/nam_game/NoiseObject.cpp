#include "pch.h"
#include "NoiseObject.h"

#include "NoiseComponent.h"

void NoiseObject::SetNoiseComponent(std::string soundName, float soundScale, float soundRange)
{
	if (!HasComponent<NoiseComponent>())
		AddComponent(NoiseComponent());

	mp_noiseComp = &GetComponent<NoiseComponent>();

	mp_noiseComp->m_soundName = soundName;
	mp_noiseComp->m_soundScale = soundScale;
	mp_noiseComp->m_soundRange = soundRange;
	mp_noiseComp->m_activated = false;
}

void NoiseObject::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
	GameObject* gameObject = GetScene()->GetGameObject(other);
	int tagOther = gameObject->GetTag();

	if (tagOther == (int)TagObject::_Player)
	{
		TriggerNoise();
		//SetActive(false);
	}
}

void NoiseObject::TriggerNoise()
{
	if (mp_noiseComp == nullptr)
		return;

	mp_noiseComp->m_activated = true;
}

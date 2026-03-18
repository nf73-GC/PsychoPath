#pragma once
#include "GameObject.h"
class Flashlight : public GameObject
{
private :

	Timer m_duration;
	Timer m_strokingTimer;
	Timer m_activateTimer;
	Timer m_desactivateTimer;
	int m_countStroking;

	float m_maxIntensity;
	bool m_isActive;
public :
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
};


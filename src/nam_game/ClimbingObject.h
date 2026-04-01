#pragma once
#include "GameObject.h"

class TriggerStartClimb;

class ClimbingObject : public GameObject
{
private :

	TriggerStartClimb* mp_triggerStart = nullptr;
public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
};


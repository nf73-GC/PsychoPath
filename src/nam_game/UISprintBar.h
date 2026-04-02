#pragma once
#include "GameObject.h"

class UIObject;

class UISprintBar : public GameObject
{
private : 
	UIObject* mp_sprintBarRect = nullptr;
	UIObject* mp_sprintBar = nullptr;

public :
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;

	void Increase(float currentSprintLimit);
	void Decrease(float currentSprintLimit);
};


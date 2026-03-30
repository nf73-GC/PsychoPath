#pragma once
#include "GameObject.h"
class UISprintBar : public GameObject
{
private : 
	GameObject* mp_sprintBarRect = nullptr;
	GameObject* mp_sprintBar = nullptr;

public :
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;

	void Increase(float currentSprintLimit);
	void Decrease(float currentSprintLimit);
};


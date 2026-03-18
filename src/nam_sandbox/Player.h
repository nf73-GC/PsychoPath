#pragma once
#include "GameObject.h"

class Player : public nam::GameObject
{
	GameObject* mp_ambientLight = nullptr;
	GameObject* mp_flashLight = nullptr;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void OnDestroy() override;

private:
	void InitLights();
	void HandleLights();
};


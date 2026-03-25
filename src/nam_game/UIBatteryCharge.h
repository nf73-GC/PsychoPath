#pragma once
#include "UISprintBar.h"
#include "constants.h"
class UIBatteryCharge : public GameObject
{
private:
	GameObject* mp_batteryCharge = nullptr;
	int m_countBatteryCharge = 11;
	int m_purcent = 90;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void UpdateBatteryCharge(float currentCharge, float maxCharge);
	void ResetUI();
};


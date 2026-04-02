#pragma once
#include "UISprintBar.h"
#include "constants.h"
class UIBatteryCharge : public GameObject
{
private:
	GameObject* mp_batteryChargeRect = nullptr;
	GameObject* mp_batteryCharge = nullptr;
	float m_batteryremaining = 0.9f;
	float m_percent = 100.f;
	float m_basePosX = 0.f;

	GameObject* mp_batteryCountText = nullptr;
	int m_batteryCount = 0;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void UpdateBatteryCharge(float currentCharge, float maxCharge);
	void ResetUI();
};


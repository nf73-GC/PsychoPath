#pragma once
#include "GameObject.h"

class UIBatteryCharge;

class Flashlight : public GameObject
{
private :

	GameObject* mp_batteryLevelText;
	UIBatteryCharge* mp_batteryCharge = nullptr;
	Timer m_batteryLevel;
	Timer m_strokingTimer;
	Timer m_activateTimer;
	Timer m_desactivateTimer;
	Timer m_replaceTimer;
	int m_countStroking;

	float m_maxIntensity;
	bool m_isActive;
public :
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;

	void ReplaceBattery();
	void StartReplaceTimer();
	void TurnOnLight(LightComponent lc);
	void TurnOffLight(LightComponent lc);
	void SwitchLight();
	void StrokingLight(float dt);
};


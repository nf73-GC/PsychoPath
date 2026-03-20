#pragma once
#include <GameObject.h>

class Door : public nam::GameObject
{
	XMFLOAT3 m_dimensions = { 1.f, 3.f, 0.05f };
	XMFLOAT3 m_pivotPoint = {};

	bool m_isClosed = true;
	bool m_isOnAnimation = false;

	//If false the pivot is on the left
	bool m_rightPivot = false;

	//Invert the direction where the door rotates
	bool m_inner = false;

	float m_angle = 0.f;
	float m_maxAngle = XM_PIDIV2;

	Timer m_animTimer;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnEnd() override;

	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void OnDestroy() override;

	void SetProperties(bool rightPivot, bool inner, float maxAngle, float animDuration);

private:
	void HandleAnimation();
};


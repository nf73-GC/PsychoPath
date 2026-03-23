#pragma once
#define CAMERA_SPEED_MOVE 20.f
#define CAMERA_SPEED_UP 3.f

#define SENSITIVITY_CAMERA 0.002f

#define DEGREE_TO_RADIAN XM_PI / 360.0f
#define PITCH_MAX 170.f * DEGREE_TO_RADIAN
#define PITCH_MIN -170.f * DEGREE_TO_RADIAN

class Camera : public GameObject
{
	GameObject* mp_appCam = nullptr;
	GameObject* mp_target = nullptr;
	DirectX::XMFLOAT3 m_yawPitchRoll = {};

	bool m_active = true;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void OnDestroy() override;

	void SetTarget(GameObject* p_target);

private:
	void FreeCamInputs(GameObject* p_appCam, float dt);
};


#pragma once
#define SENSITIVITY_CAMERA 0.002f
#define DEGREE_TO_RADIAN XM_PI / 180.f

class Camera : public GameObject
{
	GameObject* mp_appCam = nullptr;
	GameObject* mp_target = nullptr;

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


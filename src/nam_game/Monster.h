#pragma once
#include <GameObject.h>

class Monster : public nam::GameObject
{
	Mesh* mp_mesh = nullptr;
	bool m_seek = false;
	float m_fov = XM_PIDIV4;
	Timer m_afkTimer;

	float m_height = 2.f;

	bool m_isPlayerCaught = false;
	Timer m_animTimer;
public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnEnd() override;
	
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void OnDestroy() override;

	void SetSeek(bool state);

private: 
	bool IsSeeingPlayer(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player, float visionRange);

	bool IsPlayerInCone(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player);

	void HandleJumpscareAnimation();
};


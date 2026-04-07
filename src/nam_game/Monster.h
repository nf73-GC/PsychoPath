#pragma once
#include <GameObject.h>

class Monster : public nam::GameObject
{
public:
	PathFindingComponent* mp_pathComp = nullptr;

private:
	enum States
	{
		_IDLE,
		_PATROL,
		_FOLLOW,
		_PURSUIT,
		Count
	};

	StatesManager m_stateManager;

	Mesh* mp_mesh = nullptr;

	//Stats
	float m_height = 2.f;
	float m_speed = 1.f;
	float m_fov = XM_PIDIV4;
	float m_visionRange = 15.f;

	//Seeking
	Timer m_afkTimer; 
	Timer m_dontSeePlayerTimer;
	bool m_seek = false;

	//Animation
	bool m_isPlayerCaught = false;
	Timer m_animTimer;

	Vector<Node*> m_pursuitPoints;
	Node* mp_pursuitTarget;
public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnEnd() override;
	
	void CheckStates();
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void OnDestroy() override;

	void SetSeek(bool state);

	void MonsterIdle();

	void MonsterPatrol();

	void MonsterFollow();

	void MonsterPursuit();

	bool PursitIsArrived();
private: 
	bool IsSeeingPlayer(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player, float visionRange);

	bool IsPlayerInCone(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player);

	void HandleJumpscareAnimation();
};


#pragma once
#include "GameObject.h"

class Flashlight;

class Player : public GameObject
{
public : 
	enum States
	{
		_IDLE,
		_WALK,
		_RUN,
		_JUMP,
		_CROUCH,
		_SLIDE,
		_CLIMB,
		_HIDE,
		_DEATH
	};

private : 
	XMFLOAT3 m_size;
	StatesManager m_stateManager;

	Flashlight* mp_flashlight = nullptr;
	GameObject* mp_ambientLight = nullptr;

	char m_currentKey;

	bool m_isGrounded;
	bool m_doSlide;

	float m_speed;
	float m_sprintLimit;

	Timer m_slideTimer;
	Timer m_timeBeforeSlide;

	GameObject* mp_textSprintLimit = nullptr;
	GameObject* mp_textCanJump = nullptr;
	GameObject* mp_textCanSlide = nullptr;
	GameObject* mp_sprintBarRect = nullptr;
	GameObject* mp_sprintBar = nullptr;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void HandleInputs();
	void OnDestroy() override;
	void CheckState(float dt);

	//Move
	void Move(float speed, char _currentKey);
	void Jump(float _impulse);
	void Crouch();
	void StandUp();
};


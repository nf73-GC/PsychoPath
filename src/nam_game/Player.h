#pragma once
#include "GameObject.h"
#include "Inventory.h"

class Flashlight;
class UISprintBar;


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
	UISprintBar* mp_sprintBar = nullptr;
	GameObject* mp_ambientLight = nullptr;

	Inventory m_inventory;

	bool m_isGrounded;
	bool m_isClimbing;
	bool m_doSlide;

	float m_speed;
	float m_sprintLimit;

	Timer m_slideTimer;
	Timer m_timeBeforeSlide;
	Timer m_timerBeforeClimb;

	GameObject* mp_textCanJump = nullptr;
	GameObject* mp_textCanSlide = nullptr;

	XMFLOAT3 m_localMoveDir = { 0, 0, 0 };

	bool m_isPaused = false;
	DirectX::XMFLOAT3 m_camYPR = {};

	int m_batteryCount = 0;
	XMFLOAT3 m_currentClimbNormal;
	bool m_enterCollideClimb = false;

public:
	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void HandleInputs();
	void OnDestroy() override;
	void CheckStates(float dt);

	void HandleCamera(GamePad* p_0);

	//States
	void SwitchHideState();
	//Move
	void Move(float speed);
	void Jump(float _impulse);
	void Crouch();
	void StandUp();
	void Climb();
	void DownClimb();

	int GetBatteryCount();
	void IncreaseBatteryCount();
	void DecreaseBatteryCount();

	void SetActiveUI(bool state);
private:
	void UpdateChilds();
	void HandlePausing();
};


#include "pch.h"
#include "Player.h"
#include "constants.h"
using namespace DirectX;

#include "MeshRendererComponent.h"

void Player::OnInit()
{
	SetTag((int)TagObject::_Player);
	SetBehavior();

	MeshRendererComponent meshComp;

	Mesh* p_mesh = meshComp.CreateMeshInstance();
	m_size = { 1.f, 1.f, 1.f };
	p_mesh->BuildBox(m_size, { 0, 0, 1, 1 });
	AddComponent(meshComp);
	
	AddBoxCollider();

	PhysicComponent pc;
	pc.m_bounciness = 0.f;

	AddComponent(pc);

	

	m_stateManager.Init({ States::_IDLE, States::_WALK, States::_RUN, States::_JUMP, States::_CROUCH, States::_SLIDE, States::_CLIMB, States::_HIDE,States::_DEATH });
	m_stateManager.SetExclusiveActiveState(States::_IDLE);

	mp_flashlight = GetScene()->CreateGameObject<Flashlight>();
	mp_transform->AddChild(mp_flashlight->mp_transform);

	mp_ambientLight = GetScene()->CreateGameObject<GameObject>();
	{
		LightComponent lc;
		Light* pl = lc.CreateLightInstance();

		pl->SetToPointLight(0.75f, { 0, 0, 0 }, 1200.f, { 0.9f, 0.9f, 1.f });
		mp_ambientLight->AddComponent(lc);
	}

	m_isGrounded = true;
	m_doSlide = false;
	
	m_speed = PLAYER_SPEED;
	m_sprintLimit = PLAYER_RUN_LIMIT;
	m_slideTimer.Init(PLAYER_SLIDE_DURATION, false, true);
	m_timeBeforeSlide.Init(PLAYER_PAUSE_BETWEEN_SLIDE, false, true);


	//UI

	mp_sprintBar = GetScene()->CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 100,23}, {1.f,1.f,1.f,1.f});
		mp_sprintBar->AddComponent(spriteComp);
		mp_sprintBar->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.15f, WINDOW->m_clientHeight * 0.9f, 0 });
		mp_sprintBar->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RATIO_X, 1.f, 0.f });
	}

	mp_sprintBarRect = GetScene()->CreateGameObject<GameObject>();
	{
		SpriteRendererComponent spriteComp;
		spriteComp.CreateSpriteInstance();
		spriteComp.mp_sprite->BuildRect({ 100,50 }, { 0.5f,0.5f,0.5f,1.f});
		spriteComp.mp_sprite->SetTexture((int)TagTexture::_SprintBar);
		mp_sprintBarRect->AddComponent(spriteComp);
		mp_sprintBarRect->mp_transform->SetWorldPosition({ WINDOW->m_clientWidth * 0.15f, WINDOW->m_clientHeight * 0.9f, 0 });
		mp_sprintBarRect->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RECT_RATIO_X, 1.f, 0.f });
	}

	
	

	//Text Debug
	mp_textSprintLimit = GetScene()->CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* t = textComp.CreateTextInstance();
		t->SetDatas({ 32.f,32.f }, 0.65f, { 1,1,1,1 });
		std::string tlimit = "Sprint Limit : " + std::to_string(m_sprintLimit);
		t->SetText(tlimit);
		t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		mp_textSprintLimit->AddComponent(textComp);
		mp_textSprintLimit->mp_transform->SetWorldPosition({ 10, 10, 0 });
	}

	mp_textCanJump = GetScene()->CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* t = textComp.CreateTextInstance();
		t->SetDatas({ 32.f,32.f }, 0.65f, { 1,1,1,1 });
		std::string txt = "Can Jump : ";
		t->SetText(txt);
		t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		mp_textCanJump->AddComponent(textComp);
		mp_textCanJump->mp_transform->SetWorldPosition({ 10, 30, 0 });
	}

	mp_textCanSlide = GetScene()->CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* t = textComp.CreateTextInstance();
		t->SetDatas({ 32.f,32.f }, 0.65f, { 1.f,1,1,1 });
		std::string txt = "Can Slide : ";
		t->SetText(txt);
		t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		mp_textCanSlide->AddComponent(textComp);
		mp_textCanSlide->mp_transform->SetWorldPosition({ 10, 50, 0 });
	}
}

void Player::OnStart()
{
	mp_transform->SetWorldPosition({ 0, 5, 0 });
	mp_sprintBarRect->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RECT_RATIO_X, 1.f, 0.f });
}

void Player::OnUpdate()
{
	AudioManager::SetListenerData(mp_transform->GetWorldPosition(), mp_transform->GetLocalAxis(LocalAxis::_Forward), mp_transform->GetLocalAxis(LocalAxis::_Up));
	AppChrono& chrono = App::Get()->GetChrono();
	float dt = chrono.GetScaledDeltaTime();
	chrono.SetTimeWarp(1.f);
	
	HandleInputs();
	for (TransformComponent* child : mp_transform->GetChildren())
	{
		XMFLOAT3 pos = mp_transform->GetWorldPosition();

		XMFLOAT3 forward = mp_transform->GetLocalAxis(_Forward);
		float offset = 0.5f;

		pos.x += forward.x * offset;
		pos.y += forward.y * offset;
		pos.z += forward.z * offset;

		child->SetWorldPosition(pos);
		child->RotateWorldYPR(dt, 0, 0);

		XMFLOAT4 rot = APP->GetCamera()->mp_transform->GetWorldRotation();
		child->SetWorldRotation(rot);
	}

	//SceneManager& sm = App::Get()->GetSceneManager();
	
	CheckState(dt);

	//Time Before Slide Again
	if (m_doSlide == true)
	{
		m_timeBeforeSlide.Resume();
		m_timeBeforeSlide.Update(dt);
		if (m_timeBeforeSlide.IsTargetReached() == true)
		{
			m_timeBeforeSlide.ResetProgress();
			m_timeBeforeSlide.Pause();

			m_doSlide = false;
		}
	}

	//Light
	if (mp_ambientLight)
	{
		XMFLOAT3 pos = mp_transform->GetWorldPosition();
		mp_ambientLight->mp_transform->SetWorldPosition(pos);
	}

	//Text Debug
	{
		Text* t = mp_textSprintLimit->GetComponent<TextRendererComponent>().mp_text;
		std::string tlimit = "Sprint Limit : " + std::to_string(m_sprintLimit);
		t->SetText(tlimit);
	}
	{
		Text* t = mp_textCanJump->GetComponent<TextRendererComponent>().mp_text;
		std::string state = m_isGrounded ? std::string("Yes") : std::string("No");
		std::string txt = "Can Jump : " + state;
		t->SetText(txt);
	}
	{
		Text* t = mp_textCanSlide->GetComponent<TextRendererComponent>().mp_text;
		std::string state = !m_doSlide && m_isGrounded && m_stateManager.IsActiveState(States::_RUN) ? std::string("Yes") : std::string("No");
		std::string txt = "Can Slide : " + state;
		t->SetText(txt);
	}

	m_isGrounded = false;
	mp_sprintBarRect->mp_transform->SetWorldPosition({ RENDER_MANAGER->GetWindow()->m_clientWidth * 0.15f, RENDER_MANAGER->GetWindow()->m_clientHeight * 0.92f, 0 });
	mp_sprintBarRect->mp_transform->SetWorldScale({ WINDOW->m_clientWidth * SPRINT_BAR_RECT_RATIO_X, 1.f, 0.f });
}

void Player::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
	GameObject* gameObject = GetScene()->GetGameObject(other);
	int tagOther = gameObject->GetTag();

	if (tagOther == (int)TagObject::_Floor)
	{
		m_isGrounded = true;
	}
}

void Player::HandleInputs()
{
	if (m_stateManager.IsActiveState(States::_HIDE) == false)
	{
		//-----IDLE-----//
		if (!Input::IsKey(m_currentKey))
		{
			m_stateManager.SetExclusiveActiveState(States::_IDLE);
		}

		//-----WALK-----//
		if (m_stateManager.IsActiveState(States::_CLIMB) == false)
		{
			if (Input::IsKey('Z'))
			{
				m_currentKey = 'Z';
				Move(m_speed, m_currentKey);
			}
			if (Input::IsKey('S'))
			{
				m_currentKey = 'S';
				Move(m_speed, m_currentKey);
			}
		}
		if (Input::IsKey('D'))
		{
			m_currentKey = 'D';
			Move(m_speed, m_currentKey);
		}
		if (Input::IsKey('Q'))
		{
			m_currentKey = 'Q';
			Move(m_speed, m_currentKey);
		}

		//-----JUMP-----//
		if (Input::IsKeyDown(VK_SPACE) && m_isGrounded == true)
		{
			Jump(5.f);
		}
		//-----RUN-----//
		if (Input::IsKeyDown(VK_LSHIFT))
		{
			//std::cout << "PLAYER : RUN" << std::endl;
			m_stateManager.ToggleState(States::_RUN);
			if (m_sprintLimit <= 0.f)
				m_stateManager.DesactivateState(States::_RUN);
		}
		//-----CROUCH-----//
		if (Input::IsKeyDown(VK_LCONTROL))
		{
			Crouch();
		}
		else if (Input::IsKeyUp(VK_LCONTROL))
		{
			StandUp();
		}

		if (Input::IsKeyDown('F'))
		{
			mp_flashlight->SwitchLight();
		}
	}
	if (Input::IsKeyDown('R'))
	{
		mp_flashlight->StartReplaceTimer();
	}
}

void Player::OnDestroy()
{
	GetComponent<MeshRendererComponent>().DeleteMeshInstance();
}

void Player::CheckState(float dt)
{
	if (m_stateManager.IsActiveState(States::_IDLE) == true)
	{
	}
	if (m_stateManager.IsActiveState(States::_WALK) == true)
	{
		m_speed = PLAYER_SPEED * dt;
	}
	if (m_stateManager.IsActiveState(States::_RUN) == true)
	{
		m_speed = PLAYER_RUN_SPEED * dt;
		m_sprintLimit -= dt;
		float sprintRatio = m_sprintLimit / PLAYER_RUN_LIMIT;
		float maxScaleX = WINDOW->m_clientWidth * SPRINT_BAR_RATIO_X;
		float currentScaleX = maxScaleX * sprintRatio;
		mp_sprintBar->mp_transform->SetWorldScale({ currentScaleX, 1.f, 0.f });
		float scaleLost = maxScaleX - currentScaleX;
		float basePositionX = WINDOW->m_clientWidth * 0.15f;
		float newPosX = basePositionX - (scaleLost * 100.f / 2.0f);
		
		mp_sprintBar->mp_transform->SetWorldPosition({ newPosX, WINDOW->m_clientHeight * 0.92f, 0 });
		if (m_sprintLimit <= 0.f)
		{
			m_stateManager.DesactivateState(States::_RUN);
		}
	}
	if (m_stateManager.IsActiveState(States::_RUN) == false)
	{
		m_sprintLimit += dt;

		float sprintRatio = m_sprintLimit / PLAYER_RUN_LIMIT;
		float maxScaleX = WINDOW->m_clientWidth * SPRINT_BAR_RATIO_X;
		float currentScaleX = maxScaleX * sprintRatio;
		mp_sprintBar->mp_transform->SetWorldScale({ currentScaleX, 1.f, 0.f });
		float scaleLost = maxScaleX - currentScaleX;
		float basePositionX = WINDOW->m_clientWidth * 0.15f;
		float newPosX = basePositionX - (scaleLost * 100.f / 2.0f);
		mp_sprintBar->mp_transform->SetWorldPosition({ newPosX, WINDOW->m_clientHeight * 0.92f, 0 });
		if (m_sprintLimit >= PLAYER_RUN_LIMIT)
			m_sprintLimit = PLAYER_RUN_LIMIT;
	}
	if (m_stateManager.IsActiveState(States::_JUMP) == true)
	{
	}
	if (m_stateManager.IsActiveState(States::_CROUCH) == true)
	{
		m_speed = PLAYER_SPEED * dt;
	}
	if (m_stateManager.IsActiveState(States::_SLIDE) == true)
	{
		m_slideTimer.Resume();
		m_slideTimer.Update(dt);
		if (m_slideTimer.IsTargetReached() == true)
		{
			m_slideTimer.ResetProgress();
			m_slideTimer.Pause();

			m_stateManager.DesactivateState(States::_SLIDE);
			m_stateManager.DesactivateState(States::_RUN);
			m_stateManager.ActivateState(States::_CROUCH);

			m_doSlide = true;
		}
	}
	if (m_stateManager.IsActiveState(States::_CLIMB) == true)
	{

	}
	if (m_stateManager.IsActiveState(States::_DEATH) == true)
	{

	}
}

void Player::Move(float speed, char _currentKey)
{
	m_stateManager.DesactivateState(States::_IDLE);
	m_stateManager.ActivateState(States::_WALK);
	if (_currentKey == 'Z')
	{
		mp_transform->MoveWorld(speed, LocalAxis::_Forward, { 1, 0, 1 });
	}
	if (_currentKey == 'S')
	{
		mp_transform->MoveWorld(-speed, LocalAxis::_Forward, { 1, 0, 1 });
	}
	if (_currentKey == 'Q')
	{
		mp_transform->MoveWorld(-speed, LocalAxis::_Right, { 1, 0, 1 });
	}
	if (_currentKey == 'D')
	{
		mp_transform->MoveWorld(speed, LocalAxis::_Right, { 1, 0, 1 });
	}
}

void Player::Jump(float _impulse)
{
	m_stateManager.ActivateState(States::_JUMP);
	PhysicComponent& physicComp = GetComponent<PhysicComponent>();
	physicComp.AddImpulse({ 0, _impulse, 0 });
	m_isGrounded = false;
}

void Player::Crouch()
{
	if (m_stateManager.IsActiveState(States::_RUN) == true && m_doSlide == false && m_isGrounded == true)
	{
		m_stateManager.ActivateState(States::_SLIDE);
	}
	else
	{
		m_stateManager.ActivateState(States::_CROUCH);
	}
	XMFLOAT3 pos = mp_transform->GetWorldPosition();
	pos.y -= m_size.y * 0.25f;
	mp_transform->SetWorldPosition(pos);
	XMFLOAT3 scale = m_size;
	scale.y *= 0.5f;
	mp_transform->SetWorldScale(scale);
	
}

void Player::StandUp()
{
	if (m_stateManager.IsActiveState(States::_SLIDE) == true)
		m_stateManager.DesactivateState(States::_SLIDE);
	if (m_stateManager.IsActiveState(States::_CROUCH) == true)
		m_stateManager.DesactivateState(States::_CROUCH);
	XMFLOAT3 pos = mp_transform->GetWorldPosition();
	pos.y += m_size.y * 0.25f;
	mp_transform->SetWorldPosition(pos);
	XMFLOAT3 scale = { 1.f, 2.f, 1.f };
	mp_transform->SetWorldScale(m_size);
}

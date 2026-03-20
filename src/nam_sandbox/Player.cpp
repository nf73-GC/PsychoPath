#include "pch.h"
#include "Player.h"

using namespace DirectX;

#include "MeshRendererComponent.h"

void Player::OnInit()
{
	AddBoxCollider();

	PhysicComponent pc;
	pc.m_bounciness = 0.f; 
	pc.m_useGravity = false;
	AddComponent(pc);

	SetTag((int)TagObject::_Player);
	SetBehavior();

	MeshRendererComponent meshComp;

	Mesh* p_mesh = meshComp.CreateMeshInstance();
	p_mesh->BuildBox({ 0.75f, 1.5f, 0.75f }, { 0, 0, 1, 1 });
	AddComponent(meshComp);

	InitLights();
}

void Player::OnStart()
{
	mp_transform->SetWorldPosition({ 1, 0, 1 });
}

void Player::OnUpdate()
{
	AudioManager::SetListenerData(mp_transform->GetWorldPosition(), mp_transform->GetLocalAxis(LocalAxis::_Forward), mp_transform->GetLocalAxis(LocalAxis::_Up));
	HandleLights();

	AppChrono& chrono = App::Get()->GetChrono();
	float dt = chrono.GetScaledDeltaTime();

	chrono.SetTimeWarp(1.f);

	if (Input::IsKey('A'))
	{
		chrono.SetTimeWarp(10.f);
	}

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

	SceneManager& sm = App::Get()->GetSceneManager();

	float speed = 2.f * dt;

	if (Input::IsKey('Z'))
	{
		mp_transform->MoveWorld(speed, LocalAxis::_Forward, {1, 0, 1});
	}
	if (Input::IsKey('S'))
	{
		mp_transform->MoveWorld(-speed, LocalAxis::_Forward, {1, 0, 1});
	}
	if (Input::IsKey('Q'))
	{
		mp_transform->MoveWorld(-speed, LocalAxis::_Right, { 1, 0, 1 });
	}
	if (Input::IsKey('D'))
	{
		mp_transform->MoveWorld(speed, LocalAxis::_Right, { 1, 0, 1 });
	}

	if (Input::IsKey(VK_SPACE))
	{
		mp_transform->MoveWorld(speed, LocalAxis::_Up, { 0, 1, 0 });
	}
	if (Input::IsKey(VK_LCONTROL))
	{
		mp_transform->MoveWorld(-speed, LocalAxis::_Up, { 0, 1, 0 });
	}
}

void Player::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
	GameObject* gameObject = GetScene()->GetGameObject(other);
	int tagOther = gameObject->GetTag();

	//if (tagOther == (int)TagObject::_Box)
	//{
	//	XMFLOAT3 n = collisionInfo.m_normal;

	//	if (n.x == 0 && n.y == -1 && n.z == 0)
	//	{
	//		Print("On top !");
	//	}
	//}
}

void Player::OnDestroy()
{
	GetComponent<MeshRendererComponent>().DeleteMeshInstance();
}

void Player::InitLights()
{
	mp_flashLight = GetScene()->CreateGameObject<GameObject>();
	{
		LightComponent lc;
		Light* pl = lc.CreateLightInstance();

		pl->SetToSpotLight(0.f, { 0.f, 1.f, 0.f }, 15.f, { 0, 0, 0 }, cosf(12.f * DEGREE_TO_RADIAN), cosf(50.f * DEGREE_TO_RADIAN), { 1.f, 1.f, 0.85f });
		mp_flashLight->AddComponent(lc);
	}
	mp_transform->AddChild(mp_flashLight->mp_transform);

	mp_ambientLight = GetScene()->CreateGameObject<GameObject>();
	{
		LightComponent lc;
		Light* pl = lc.CreateLightInstance();

		pl->SetToPointLight(1.f, { 0, 0, 0 }, 1200.f, { 0.9f, 0.9f, 1.f });
		mp_ambientLight->AddComponent(lc);
	}
}

void Player::HandleLights()
{
	if (mp_ambientLight)
	{
		XMFLOAT3 pos = mp_transform->GetWorldPosition();
		mp_ambientLight->mp_transform->SetWorldPosition(pos);
	}

	static bool activated = false;

	if (Input::IsKeyDown('P'))
	{
		int val = activated ? 1.f : 0.f;

		mp_flashLight->GetComponent<LightComponent>().mp_light->m_intensity = val;

		activated = !activated;

		AudioManager::PlaySound("Vine", 1.f);
	}
}

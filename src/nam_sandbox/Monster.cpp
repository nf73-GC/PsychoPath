#include "pch.h"
#include "Monster.h"

void Monster::OnInit()
{
	SetBehavior();

	mp_mesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	mp_mesh->BuildCapsule(0.25f, 10, 10, m_height, { 0, 0, 1, 1 });
	mp_mesh->SetMaterialTag((int)TagMaterial::_MONSTER);
	mp_mesh->SetToDynamic(1'000'000, 3'000'000);

	float eyeHeight = m_height * 0.5f - 0.25f;

	for (int x = -1; x < 2; x += 2)
	{
		mp_mesh->BuildIcoSphere(0.1f, 3, { 1, 1, 1, 1 }, { (float)x * 0.15f, eyeHeight, 0.25f });
		mp_mesh->BuildIcoSphere(0.075f, 3, { 0, 0, 0, 1 }, { (float)x * 0.15f, eyeHeight, 0.3f });
	}

	MeshRendererComponent meshComp;
	meshComp.SetMeshInstance(mp_mesh);

	AddComponent(meshComp);

	SetTag((int)TagObject::_Monster);

	AddBoxCollider();

	//PhysicComponent pc;
	//pc.m_mass = 50;
	//pc.m_bounciness = 0.f;
	//AddComponent(pc);

	m_afkTimer.Init(2.f);


}

void Monster::OnStart()
{
	//XMFLOAT3 pos = { -0.1f, -1.f, -8.f };
	//mp_transform->SetWorldPosition(pos);
}

void Monster::OnUpdate()
{

	GameObject* p_player = GetScene()->GetFirstGameObjectWithTag((int)TagObject::_Player);

	if (p_player == nullptr)
		return;

	XMFLOAT3 m = mp_transform->GetWorldPosition();
	XMFLOAT3 p = p_player->mp_transform->GetWorldPosition();

	XMFLOAT3 dir = Maths::GetDirection(m, p);
	XMVECTOR dirV = XMLoadFloat3(&dir);

	float dt = CHRONO.GetScaledDeltaTime();

	if (IsSeeingPlayer(m, p, p_player, 10.f))
		SetSeek(true);

	//if (m_seek)
	//{
	///*	mp_transform->LookToWorld(dir);
	//	mp_transform->MoveWorld(dt * 2.f, _Forward, { 1, 0, 1 });*/
	//}
	//else
	//{
	//	if (m_afkTimer.IsTargetReached())
	//	{
	//		if ()
	//			SetSeek(true);
	//	}
	//	else
	//		m_afkTimer.Update(dt);
	//}

}

void Monster::OnEnd()
{
}

void Monster::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void Monster::OnDestroy()
{
}

void Monster::SetSeek(bool state)
{
	m_seek = state;

	if (m_seek)
	{
		Print("Monster heard you ! You're in the merde");
		AudioManager::PlayMusic("SkyHigh", 1.f, true, true);
		AudioManager::PlaySound("Vine", 1.f);
		MATERIAL_MANAGER.ChangeMaterial((int)TagMaterial::_MONSTER, -1, -1, { 1, 0.25f, 0.25f });
	}
	else
	{
		AudioManager::PlayMusic("Windfall", 0.25f, true, false);
		MATERIAL_MANAGER.ChangeMaterial((int)TagMaterial::_MONSTER, -1, -1, { 1, 1, 1 });
		m_afkTimer.ResetProgress();
	}
}

bool Monster::IsSeeingPlayer(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player, float visionRange)
{
	if (IsPlayerInCone(m, p, p_player) == false)
		return false;

	float monsterPlayerDist = sqrtf(Maths::GetSquareDistance(m, p));

	bool blocked = false;
	Vector<GameObject*> objs = GetScene()->GetAllGameObjectsWithTag(
		{ (int)TagObject::_Floor, (int)TagObject::_WallIsolate, (int)TagObject::_WallPaper }, true
	);

	for (GameObject* obj : objs)
	{
		if (obj->HasComponent<BoxColliderComponent>() == false)
			continue;

		BoxColliderComponent& bc = obj->GetComponent<BoxColliderComponent>();
		DirectX::BoundingOrientedBox box = bc.m_box;

		XMFLOAT3 dir = Maths::GetDirection(m, p);
		XMVECTOR dirV = XMLoadFloat3(&dir);

		float hitDist = 0;
		if (box.Intersects(XMLoadFloat3(&m), dirV, hitDist) && hitDist < monsterPlayerDist)
		{
			blocked = true;
			break;
		}
	}

	if (blocked)
		return false;

	return monsterPlayerDist <= visionRange;
}

bool Monster::IsPlayerInCone(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player)
{
	if (p_player->HasComponent<BoxColliderComponent>() == false)
		return false;

	BoxColliderComponent& bc = p_player->GetComponent<BoxColliderComponent>();
	DirectX::BoundingOrientedBox box = bc.m_box;

	XMVECTOR monsterPos = XMLoadFloat3(&m);
	XMVECTOR playerPos = XMLoadFloat3(&p);

	XMVECTOR dirV = XMVector3Normalize(playerPos - monsterPos);

	XMFLOAT3 forward = mp_transform->GetLocalAxis(_Forward);
	XMVECTOR forwardV = XMLoadFloat3(&forward);

	//Notes :
	//dot = 1 -> cos(0) = colinear
	//dot = 0 -> cos(90) = orthogonal
	//dot = -1 -> cos(180) = oppose

	float dot = XMVectorGetX(XMVector3Dot(forwardV, dirV));
	float minDot = cosf(m_fov * 0.5f);

	bool result = (dot >= minDot);

	return result;
}

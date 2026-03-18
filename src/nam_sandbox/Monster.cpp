#include "pch.h"
#include "Monster.h"

void Monster::OnInit()
{
	SetBehavior();

	MeshRendererComponent meshComp;
	Mesh* p_mesh = meshComp.CreateMeshInstance();

	p_mesh->BuildCapsule(0.25f, 10, 10, 1.f, { 0, 0, 1, 1 });
	p_mesh->SetMaterialTag((int)TagMaterial::_MONSTER);

	for (int x = -1; x < 2; x += 2)
	{
		p_mesh->BuildIcoSphere(0.1f, 3, { 1, 1, 1, 1 }, {(float)x * 0.15f, 0.25f, 0.25f});
		p_mesh->BuildIcoSphere(0.075f, 3, { 0, 0, 0, 1 }, { (float)x * 0.15f, 0.25f, 0.3f });
	}

	AddComponent(meshComp);

	SetTag((int)TagObject::_Monster);

	AddBoxCollider();

	PhysicComponent pc;
	pc.m_mass = 50;
	pc.m_bounciness = 0.f;
	AddComponent(pc);

	m_afkTimer.Init(2.f);
}

void Monster::OnStart()
{
	XMFLOAT3 pos = { -0.1f, -1.f, -8.f };
	mp_transform->SetWorldPosition(pos);
}

void Monster::OnUpdate()
{
	GameObject* p_player = GetScene()->GetFirstGameObjectWithTag((int)TagObject::_Player);

	if (p_player == nullptr)
		return;

	XMFLOAT3 m = mp_transform->GetWorldPosition();
	m.y = 0.f;
	XMVECTOR monsterPos = XMLoadFloat3(&m);

	XMFLOAT3 p = p_player->mp_transform->GetWorldPosition();
	p.y = 0.f;
	XMVECTOR playerPos = XMLoadFloat3(&p);

	XMFLOAT3 dir = {};
	XMStoreFloat3(&dir, XMVector3Normalize(XMVectorSubtract(playerPos, monsterPos)));
	XMVECTOR dirV = XMLoadFloat3(&dir);

	float dt = CHRONO.GetScaledDeltaTime();
	if (m_seek)
	{
		mp_transform->LookToWorld(dir);
		mp_transform->MoveWorld(dt * 2.f, _Forward, { 1, 0, 1 });
	}
	else
	{
		if (m_afkTimer.IsTargetReached())
		{
			if (IsSeeingPlayer(m, p, p_player, 1000.f))
				SetSeek(true);
		}
		else
			m_afkTimer.Update(dt);
	}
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

	if(m_seek)
		MATERIAL_MANAGER.ChangeMaterial((int)TagMaterial::_MONSTER, -1, -1, { 1, 0.25f, 0.25f });
	else
	{
		MATERIAL_MANAGER.ChangeMaterial((int)TagMaterial::_MONSTER, -1, -1, { 1, 1, 1 });
		m_afkTimer.ResetProgress();
	}
}

bool Monster::IsSeeingPlayer(XMFLOAT3 m, XMFLOAT3 p, GameObject* p_player, float visionRange)
{
	{
		if (p_player->HasComponent<BoxColliderComponent>() == false)
			return false;

		BoxColliderComponent& bc = p_player->GetComponent<BoxColliderComponent>();
		DirectX::BoundingOrientedBox box = bc.m_box;

		float hitDist = 0;

		bool m_isSeen = false;
		int raysPerSide = 5.f;

		float step = (box.Extents.y) / (raysPerSide + 0.5f);

		for (int i = -raysPerSide; i < raysPerSide + 1; i++)
		{
			XMFLOAT3 forward = mp_transform->GetLocalAxis(_Forward);
			forward.y += i * step;

			XMVECTOR forwardV = XMVector3Normalize(XMLoadFloat3(&forward));

			if (box.Intersects(XMLoadFloat3(&m), forwardV, hitDist))
			{
				m_isSeen = true;
				break;
			}
		}

		if (m_isSeen == false)
			return false;
	}

	float dx = (m.x - p.x);
	float dy = (m.y - p.y);
	float dz = (m.z - p.z);

	float sqrSoundDist = dx * dx + dy * dy + dz * dz;

	Vector<GameObject*> objs = GetScene()->GetAllGameObjectsWithTag({ (int)TagObject::_WallIsolate, (int)TagObject::_WallPaper });
	for (GameObject* obj : objs)
	{
		if (obj->HasComponent<BoxColliderComponent>() == false)
			continue;

		BoxColliderComponent& bc = obj->GetComponent<BoxColliderComponent>();
		DirectX::BoundingOrientedBox box = bc.m_box;

		bool allRaysBlocked = true;
		float hitDist = 0;

		XMFLOAT3 forward = mp_transform->GetLocalAxis(_Forward);
		XMVECTOR forwardV = XMLoadFloat3(&forward);

		if (box.Intersects(XMLoadFloat3(&m), forwardV, hitDist) == false)
		{
			allRaysBlocked = false;
			break;
		}

		if (allRaysBlocked)
		{
			if (hitDist * hitDist < sqrSoundDist)
			{
				return false;
			}
		}
	}

	return sqrSoundDist <= visionRange * visionRange;
}

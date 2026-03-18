#include "pch.h"
#include "NoiseSystem.h"

#include <App.h>

#include "NoiseComponent.h"

#include <DirectXMath.h>
#include <DirectXCollision.h>

#include "Monster.h"

void NoiseSystem::SetMonsterTag(int tag)
{
	m_monsterTag = tag;
}

void NoiseSystem::Update(Ecs& ecs)
{
	Scene* p_scene = SCENE_MANAGER.GetScene((int)TagScene::_Main);

	if (p_scene->IsActive() == false)
		return;

	GameObject* p_monster = p_scene->GetFirstGameObjectWithTag((int)TagObject::_Monster);

	if (p_monster == nullptr)
		return;

	XMFLOAT3 monsterPos = p_monster->mp_transform->GetWorldPosition();

	auto IsMonsterOnlyInSoundRange = [&](XMFLOAT3 monsterPos, XMFLOAT3 soundPos, float soundRange) -> bool
		{
			float sqrSoundDist = Maths::GetSquareDistance(monsterPos, soundPos);

			Vector<GameObject*> objs = p_scene->GetAllGameObjectsWithTag({ (int)TagObject::_WallIsolate });

			for (GameObject* obj : objs)
			{
				if (obj->HasComponent<BoxColliderComponent>() == false)
					continue;

				BoxColliderComponent& bc = obj->GetComponent<BoxColliderComponent>();
				DirectX::BoundingOrientedBox box = bc.m_box;

				bool allRaysBlocked = true;
				float hitDist = 0;

				XMFLOAT3 dir = Maths::GetDirection(monsterPos, soundPos);

				if (box.Intersects(XMLoadFloat3(&soundPos), XMLoadFloat3(&dir), hitDist) == false)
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

			return sqrSoundDist <= soundRange * soundRange;
		};

	ecs.ForEach<NoiseComponent, TransformComponent>([&](u32& entity, NoiseComponent& nc, TransformComponent& transform)
		{
			transform.UpdateWorldData();

			if (nc.m_activated == false)
				return;

			nc.m_activated = false;

			XMFLOAT3 soundPos = transform.GetWorldPosition();

			AudioManager::PlaySound(nc.m_soundName, nc.m_soundScale, soundPos, true);

			if (IsMonsterOnlyInSoundRange(monsterPos, soundPos, nc.m_soundRange))
			{
				Monster* p_monsterCast = (Monster*)p_monster;

				p_monsterCast->SetSeek(true);
			}
		});
}

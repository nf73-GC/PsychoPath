#include "pch.h"
#include "InteractorSystem.h"
#include "InteractComponent.h"


namespace nam
{
	void InteractorSystem::InitTextInteract()
	{
		mp_text = SCENE_MANAGER.GetScene((int)TagScene::_Main)->CreateGameObject<GameObject>();
		TextRendererComponent textComp;
		Text* t = textComp.CreateTextInstance();
		t->SetDatas({ 40.f,40.F }, 0.50f, { 1,1,1,1 });
		t->SetText("E");
		mp_text->AddComponent(textComp);
	}

	void InteractorSystem::SetPositiontoInteract(TransformComponent& tc)
	{
		XMVECTOR worldPos = XMLoadFloat3(&tc.GetWorldPosition());

		XMMATRIX world = XMLoadFloat4x4(&tc.GetWorldMatrix());
		XMMATRIX view = XMLoadFloat4x4(&APP->GetCamera()->GetComponent<CameraComponent>().);
		XMMATRIX proj = XMLoadFloat4x4(&APP->GetCamera()->GetComponent<CameraComponent>().m_proj);
		// Projection 3D -> 2D
		XMVECTOR projected = XMVector3Project(worldPos,0.0f, 0.0f,
			APP->GetWindow().m_clientWidth, APP->GetWindow().m_clientHeight, 
			0.0f, 1.0f,
			proj,
			view,
			world,
		);

		XMFLOAT3 screenPos;
		XMStoreFloat3(&screenPos, projected);

		XMFLOAT2 WorldToScreen = { screenPos.x, screenPos.y };

		mp_text->mp_transform->SetWorldPosition({ screenPos.x , screenPos.y,0 });
	}

	void InteractorSystem::Update(Ecs& ecs)
	{
		m_objectDetected = false;

		ecs.ForEach<InteractComponent, TransformComponent>(
			[&](u32 e, InteractComponent& c, TransformComponent& t)
			{
				if (m_objectDetected)
					return;

					m_objectDetected = (IsInTheDetectionCone(e, t));
					if (m_objectDetected)
						SetPositiontoInteract(t);

			}
		);
	}
	bool InteractorSystem::IsInTheDetectionCone(u32 e ,TransformComponent& tc)
	{
		GameObject* object = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(e);
		GameObject* playerObject = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);

		BoxColliderComponent& boxCollider = object->GetComponent<BoxColliderComponent>();
		TransformComponent& pt = playerObject->GetComponent<TransformComponent>();

		if (&boxCollider == nullptr)
			return;

		DirectX::BoundingOrientedBox box = boxCollider.m_box;

		XMVECTOR playerPos = XMLoadFloat3(&tc.GetWorldPosition());
		XMVECTOR objectPos = XMLoadFloat3(&pt.GetWorldPosition());

		XMVECTOR dirV = XMVector3Normalize(objectPos - playerPos);

		XMFLOAT3 forward = pt.GetLocalAxis(_Forward);
		XMVECTOR forwardV = XMLoadFloat3(&forward);

		//Notes :
		//dot = 1 -> cos(0) = colinear
		//dot = 0 -> cos(90) = orthogonal
		//dot = -1 -> cos(180) = oppose

		float dot = XMVectorGetX(XMVector3Dot(forwardV, dirV));
		float fov = 0.523598775598f;
		float minDot = cosf(fov * 0.5f);

		bool result = (dot >= minDot);

		if (result == false)
			return;
		XMFLOAT3 dir = Maths::GetDirection(pt.GetWorldPosition(), tc.GetWorldPosition());
		XMVECTOR dirV = XMLoadFloat3(&dir);

		float monsterPlayerDist = sqrtf(Maths::GetSquareDistance(pt.GetWorldPosition(), tc.GetWorldPosition()));

		float hitDist = 0;
		if (!box.Intersects(XMLoadFloat3(&pt.GetWorldPosition()), dirV, hitDist) && hitDist < monsterPlayerDist)
			return false;

		if ( hitDist <= 1.f)
			return true ;


	}
}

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
		t->SetDatas({ 1.f, 1.f }, { 1,1,1,1 }, (int)TagTexture::_FontSen, "Sen");
		t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		t->SetText("[]");
		mp_text->AddComponent(textComp);
	}

	void InteractorSystem::SetPositiontoInteract(TransformComponent& tc)
	{
		XMFLOAT3 transformPos = tc.GetWorldPosition();
		XMVECTOR worldPos = XMLoadFloat3(&transformPos);

		XMMATRIX world = XMLoadFloat4x4(&tc.GetWorldMatrix());
		XMMATRIX view = XMLoadFloat4x4(&APP->GetCamera()->GetComponent<CameraComponent>().m_view);
		XMMATRIX proj = XMLoadFloat4x4(&APP->GetCamera()->GetComponent<CameraComponent>().m_proj);

		XMVECTOR projected = XMVector3Project(worldPos, 0.0f, 0.0f,
			WINDOW->m_clientWidth, WINDOW->m_clientHeight,
			0.0f, 1.0f,
			proj,
			view,
			XMMatrixIdentity()
		);

		XMFLOAT3 screenPos;
		XMStoreFloat3(&screenPos, projected);

		XMFLOAT2 worldToScreen = { screenPos.x, screenPos.y };

		Text* p_text = mp_text->GetComponent<TextRendererComponent>().mp_text;

		XMFLOAT2 offsetsToCenter = mp_text->GetComponent<TextRendererComponent>().mp_text->GetOffsetsToCenter();
		worldToScreen.x -= offsetsToCenter.x;
		worldToScreen.y -= offsetsToCenter.y;

		mp_text->mp_transform->SetWorldPosition({ worldToScreen.x , worldToScreen.y,0 });
		mp_text->SetActive(true);
	}

	void InteractorSystem::Update(Ecs& ecs)
	{
		if (CHRONO.IsFrozen())
			return;

		m_objectDetected = false;
		mp_text->SetActive(false);

		ecs.ForEach<InteractComponent, TransformComponent>(
			[&](u32 e, InteractComponent& c, TransformComponent& t)
			{
				if (m_objectDetected)
					return;

				m_objectDetected = IsInTheDetectionCone(e, t);
				if (m_objectDetected)
				{
					SetPositiontoInteract(t);
					if (Input::IsKeyDown('E'))
					{
						auto a = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(e);

						c.ActivateInteraction(e);

						if (c.OnTrigger != nullptr)
							c.OnTrigger();
					}
				}
			}
		);
	}
	bool InteractorSystem::IsInTheDetectionCone(u32 e, TransformComponent& tc)
	{
		GameObject* object = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetGameObject(e);
		GameObject* playerObject = SCENE_MANAGER.GetScene((int)TagScene::_Main)->GetFirstGameObjectWithTag((int)TagObject::_Player);

		BoxColliderComponent& boxCollider = object->GetComponent<BoxColliderComponent>();
		TransformComponent& pt = playerObject->GetComponent<TransformComponent>();

		if (&boxCollider == nullptr)
			return false;

		DirectX::BoundingOrientedBox box = boxCollider.m_box;
		XMFLOAT3 oPos = tc.GetWorldPosition();
		XMFLOAT3 pPos = pt.GetWorldPosition();
		XMVECTOR playerPos = XMLoadFloat3(&pPos);
		XMVECTOR objectPos = XMLoadFloat3(&oPos);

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
			return false;

		XMFLOAT3 dir = Maths::GetDirection(pt.GetWorldPosition(), tc.GetWorldPosition());
		XMVECTOR VectorDir = XMLoadFloat3(&dir);

		float monsterPlayerDist = sqrtf(Maths::GetSquareDistance(pt.GetWorldPosition(), tc.GetWorldPosition()));

		float hitDist = 0;
		if (!box.Intersects(XMLoadFloat3(&pPos), dirV, hitDist) && hitDist < monsterPlayerDist)
			return false;

		if (hitDist > 1.f)
			return false;

		return true;

	}
}

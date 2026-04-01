#include "pch.h"
#include "ClimbingObject.h"
#include "TriggerStartClimb.h"
#include "TriggerFinishClimb.h"

void ClimbingObject::OnInit()
{
	SetBehavior();
	Mesh* p_objectMesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_objectMesh->BuildBox({ 3.f, 0.15f, 0.15f }, { 1, 1, 1, 1 });
	p_objectMesh->SetTexture((int)TagTexture::_Floor);

	//To Remove
	MeshRendererComponent ObjectMeshComp;
	ObjectMeshComp.SetMeshInstance(p_objectMesh);
	AddComponent(ObjectMeshComp);

	mp_triggerStart = GetScene()->CreateGameObject<TriggerStartClimb>();
	mp_triggerFinish = GetScene()->CreateGameObject<TriggerFinishClimb>();
	
}

void ClimbingObject::OnStart()
{
}

void ClimbingObject::OnUpdate()
{
	mp_triggerStart->mp_transform->SetWorldPosition({ mp_transform->GetWorldPosition().x + 1.5f
		,mp_transform->GetWorldPosition().y - 0.5f,mp_transform->GetWorldPosition().z });

	mp_triggerFinish->mp_transform->SetWorldPosition({ mp_transform->GetWorldPosition().x - 1.5f
		,mp_transform->GetWorldPosition().y - 0.5f,mp_transform->GetWorldPosition().z });
}

void ClimbingObject::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

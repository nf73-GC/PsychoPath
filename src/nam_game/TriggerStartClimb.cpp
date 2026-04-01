#include "pch.h"
#include "TriggerStartClimb.h"

void TriggerStartClimb::OnInit()
{
	SetBehavior();
	SetTag((int)TagObject::_Trigger_Start_Climb);

	//To remove
	Mesh* p_objectMesh = RENDER_ITEM_MANAGER.CreateRenderItem<Mesh>();
	p_objectMesh->BuildBox({ 0.5f, 1, 0.5f }, { 1, 1, 1, 1 });
	p_objectMesh->SetTexture((int)TagTexture::_Floor);

	MeshRendererComponent ObjectMeshComp;
	ObjectMeshComp.SetMeshInstance(p_objectMesh);
	AddComponent(ObjectMeshComp);
	AddBoxCollider();

	//GetComponent<BoxColliderComponent>().CreateManualBox({ 0.5f, 1, 0.5f });
}
	
void TriggerStartClimb::OnStart()
{
}

void TriggerStartClimb::OnUpdate()
{
}

void TriggerStartClimb::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
	GameObject* gameObject = GetScene()->GetGameObject(other);
	int tagOther = gameObject->GetTag();

	if (tagOther == (int)TagObject::_Player)
	{
		std::cout << "COLLISION : <TRIGGER>" << std::endl;
		SetActive(false);
	}
	
}

#include "pch.h"
#include "Locker.h"
#include "InteractComponent.h"

void Locker::OnInit()
{
	SetBehavior();
	SetTag((int)TagObject::_Locker);

	AddBoxCollider();

	mp_transform->SetWorldPosition({ 0,1,0 });

	InteractComponent ic;
	ic.InitInteract(InteractionType::Locker);
	AddComponent(ic);
}

void Locker::OnStart()
{
	
}

void Locker::OnUpdate()
{

}

void Locker::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{

}

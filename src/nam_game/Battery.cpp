#include "pch.h"
#include "Battery.h"
#include "InteractComponent.h"

void Battery::OnInit()
{
	SetBehavior();

	SetTag((int)TagObject::_Battery);

	AddBoxCollider();

	InteractComponent ic;
	ic.InitInteract(InteractionType::Battery);
	AddComponent(ic);
}

void Battery::OnStart()
{
}

void Battery::OnUpdate()
{
}

void Battery::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

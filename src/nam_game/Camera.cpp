#include "pch.h"
#include "Camera.h"

void Camera::OnInit()
{
	//SetTag((int)TagObject::_Camera);
	//SetBehavior();
}

void Camera::OnStart()
{
}

void Camera::OnUpdate()
{
}

void Camera::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void Camera::OnDestroy()
{
}

void Camera::SetTarget(GameObject* p_target)
{
	//mp_target = p_target;
}

void Camera::FreeCamInputs(GameObject* p_appCam, float dt)
{
	//float flySpeed = 10.f * dt;

	//if (Input::IsKey('Z'))
	//{
	//	p_appCam->mp_transform->MoveWorld(flySpeed, LocalAxis::_Forward, { 1, 0, 1 });
	//}
	//if (Input::IsKey('S'))
	//{
	//	p_appCam->mp_transform->MoveWorld(-flySpeed, LocalAxis::_Forward, { 1, 0, 1 });
	//}
	//if (Input::IsKey('Q'))
	//{
	//	p_appCam->mp_transform->MoveWorld(-flySpeed, LocalAxis::_Right, { 1, 0, 1 });
	//}
	//if (Input::IsKey('D'))
	//{
	//	p_appCam->mp_transform->MoveWorld(flySpeed, LocalAxis::_Right, { 1, 0, 1 });
	//}
	//if (Input::IsKey(VK_SPACE))
	//{
	//	p_appCam->mp_transform->MoveWorld(flySpeed, LocalAxis::_Up, { 0, 1, 0 });
	//}
	//if (Input::IsKey(VK_LCONTROL))
	//{
	//	p_appCam->mp_transform->MoveWorld(-flySpeed, LocalAxis::_Up, { 0, 1, 0 });
	//}
}

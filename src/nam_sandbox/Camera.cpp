#include "pch.h"
#include "Camera.h"

void Camera::OnInit()
{
	SetTag((int)TagObject::_Camera);
	SetBehavior();
}

void Camera::OnStart()
{
}

void Camera::OnUpdate()
{
	App* app = App::Get();

	SceneManager& sm = app->GetSceneManager();

	float dt = app->GetChrono().GetScaledDeltaTime();

	GameObject* appCamera = app->GetCamera();

	XMFLOAT3 posTarget = mp_transform->GetWorldPosition();
	GameObject* target = mp_target;

	if (target != nullptr)
	{
		posTarget = target->mp_transform->GetWorldPosition();
		mp_transform->SetWorldPosition(posTarget);
	}
	appCamera->mp_transform->SetWorldPosition(posTarget);

	if (Input::IsKeyDown(VK_TAB)) { m_active = !m_active; }

	if (m_active)
	{
		Input::HideMouse();

		Window& window = app->GetWindow();
		XMFLOAT2 size = XMFLOAT2((float)window.m_clientWidth, (float)window.m_clientHeight);
		XMFLOAT2 centerSize = XMFLOAT2(size.x * 0.5f, size.y * 0.5f);
		Input::UpdateMouseDelta();
		XMFLOAT2 posMouse = Input::GetMousePostion();
		XMFLOAT2 delta = Input::GetMouseDelta();
		Input::SetMousePosition(centerSize);

		// Rotation
		m_yawPitchRoll.x += (int)delta.x * SENSITIVITY_CAMERA;
		m_yawPitchRoll.y += (int)delta.y * SENSITIVITY_CAMERA;

		m_yawPitchRoll.y = std::clamp(m_yawPitchRoll.y, PITCH_MIN, PITCH_MAX);

		float angleZero = 0.f;

		if (mp_target != nullptr)
		{
			mp_target->mp_transform->SetWorldYPR(m_yawPitchRoll.x, angleZero, angleZero);
		}

		if (appCamera)
		{
			appCamera->mp_transform->SetLocalYPR(m_yawPitchRoll.x, m_yawPitchRoll.y, angleZero);
		}
	}
	else
	{
		Input::ShowMouse();
	}
}

void Camera::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void Camera::OnDestroy()
{
}

void Camera::SetTarget(GameObject* p_target)
{
	mp_target = p_target;
}
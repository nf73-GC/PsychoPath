#include "pch.h"
#include "Flashlight.h"

void Flashlight::OnInit()
{
	m_duration.Init(120.f, false, true);
	m_strokingTimer.Init(120.f * 0.05f, false, true);
	m_desactivateTimer.Init(0.1f, false, true);
	m_activateTimer.Init(0.1f, false, true);

	m_maxIntensity = MAX_INTENSITY;
	m_isActive = false;

	LightComponent lc;
	Light* pl = lc.CreateLightInstance();

	pl->SetToSpotLight(0.f, { 0.f, 1.f, 0.f }, 12.f, { 0, 0, 0 }
	, cosf(12.f * DEGREE_TO_RADIAN), cosf(40.f * DEGREE_TO_RADIAN), { 1.f, 1.f, 0.85f });
	AddComponent(lc);
}

void Flashlight::OnStart()
{
}

void Flashlight::OnUpdate()
{
	AppChrono& chrono = App::Get()->GetChrono();
	float dt = chrono.GetScaledDeltaTime();

	LightComponent lc = GetComponent<LightComponent>();

	if (Input::IsKeyDown('F'))
	{
		int val = m_isActive ? m_maxIntensity : 0.f;
		lc.mp_light->m_intensity = val;
		m_isActive = !m_isActive;
		if (m_isActive == true)
			m_duration.Resume();
		else
			m_duration.Pause();
	}
		
	m_duration.Update(dt);
	if (m_duration.IsTargetReached() == true)
	{
		m_duration.ResetProgress();
		m_duration.Pause();
		m_maxIntensity = 0.f;
	}

	float timeRemaining = (m_duration.GetProgress() / m_duration.GetTargetTime()) * 100.f;
	if(timeRemaining >= 75.f)
	{
		//m_maxIntensity -= dt;
	}
	if (timeRemaining >= 75.f)
	{
		
		m_strokingTimer.Resume();
		m_strokingTimer.Update(dt);
		m_activateTimer.Update(dt);
		m_desactivateTimer.Update(dt);
		if (m_strokingTimer.IsTargetReached() == true)
		{
			m_strokingTimer.ResetProgress();
			m_desactivateTimer.ResetProgress();
			m_activateTimer.ResetProgress();
			m_desactivateTimer.Resume();
			m_activateTimer.Pause();
			m_countStroking = 0;
		}
		if (m_strokingTimer.IsTargetReached() == false)
		{
			if (m_desactivateTimer.IsTargetReached() == true)
			{
				m_desactivateTimer.ResetProgress();
				m_desactivateTimer.Pause();
				m_activateTimer.Resume();
				m_isActive = false;
				m_countStroking++;
			}
			if (m_activateTimer.IsTargetReached() == true)
			{
				m_activateTimer.ResetProgress();
				m_activateTimer.Pause();
				m_desactivateTimer.Resume();
				m_isActive = true;
				m_countStroking++;
			}
		}
		if (m_countStroking >= 4)
		{
			m_activateTimer.ResetProgress();
			m_desactivateTimer.ResetProgress();
			m_desactivateTimer.Pause();
			m_activateTimer.Pause();
			
		}
	}

	if (m_isActive == true)
	{
		if (m_maxIntensity <= 0.f)
			m_isActive = false;
		lc.mp_light->m_intensity = m_maxIntensity;
	}
	if (m_isActive == false)
	{
		lc.mp_light->m_intensity = 0.f;
	}
}

void Flashlight::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

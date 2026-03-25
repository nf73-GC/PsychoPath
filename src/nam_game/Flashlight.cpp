#include "pch.h"
#include "Flashlight.h"
#include "constants.h"
#include "UIBatteryCharge.h"
void Flashlight::OnInit()
{
	SetBehavior();

	
	mp_batteryLevelText = GetScene()->CreateGameObject<GameObject>();
	{
		TextRendererComponent textComp;
		Text* t = textComp.CreateTextInstance();
		t->SetDatas({ 32.f,32.f }, 0.65f, { 1,1,1,1 });
		std::string txt = "Battery Level : ";
		t->SetText(txt);
		t->SetToDynamic(MAX_TEXT_VERTICES, MAX_TEXT_INDICES);
		mp_batteryLevelText->AddComponent(textComp);
		mp_batteryLevelText->mp_transform->SetWorldPosition({ 10, 70, 0 });
	}

	m_batteryLevel.Init(MAX_BATTERY, true, true);
	m_strokingTimer.Init(BATTERY_PAUSE_BETWEEN_STROKING, false, true);
	m_desactivateTimer.Init(0.1f, false, true);
	m_activateTimer.Init(0.1f, false, true);
	m_replaceTimer.Init(3.f, false, true);

	m_maxIntensity = MAX_INTENSITY;
	m_isActive = false;

	LightComponent lc;
	Light* pl = lc.CreateLightInstance();

	pl->SetToSpotLight(0.f, { 0.f, 1.f, 0.f }, 12.f, { 0, 0, 0 }
	, cosf(12.f * DEGREE_TO_RADIAN), cosf(40.f * DEGREE_TO_RADIAN), { 1.f, 1.f, 0.85f });
	AddComponent(lc);

	mp_batteryCharge = GetScene()->CreateGameObject<UIBatteryCharge>();

}

void Flashlight::OnStart()
{
}

void Flashlight::OnUpdate()
{
	AppChrono& chrono = App::Get()->GetChrono();
	float dt = chrono.GetScaledDeltaTime();

	LightComponent lc = GetComponent<LightComponent>();

	m_batteryLevel.Update(dt);
	m_replaceTimer.Update(dt);
	
	StrokingLight(dt);
	TurnOnLight(lc);
	TurnOffLight(lc);
	ReplaceBattery();
	mp_batteryCharge->UpdateBatteryCharge(m_batteryLevel.GetProgress(), m_batteryLevel.GetTargetTime());

	//Debug Text
	{
		Text* t = mp_batteryLevelText->GetComponent<TextRendererComponent>().mp_text;
		std::string tlevel = std::to_string(m_batteryLevel.GetProgress());
		std::string txt = "Battery Level : " + tlevel;
		t->SetText(txt);
	}
}

void Flashlight::OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo)
{
}

void Flashlight::ReplaceBattery()
{
	
	if (m_replaceTimer.IsTargetReached() == true)
	{
		m_replaceTimer.ResetProgress();
		m_replaceTimer.Pause();
		m_batteryLevel.ResetProgress();
		m_batteryLevel.Resume();
		m_isActive = true;
		mp_batteryCharge->ResetUI();
	}
}

void Flashlight::StartReplaceTimer()
{
	m_replaceTimer.Resume();
	m_batteryLevel.Pause();
	m_isActive = false;
}

void Flashlight::TurnOnLight(LightComponent lc)
{
	if (m_isActive == true)
	{
		if (m_maxIntensity <= 0.f)
			m_isActive = false;
		lc.mp_light->m_intensity = m_maxIntensity;
	}

}

void Flashlight::TurnOffLight(LightComponent lc)
{
	if (m_batteryLevel.IsTargetReached() == true)
	{
		m_batteryLevel.Pause();
		m_isActive = false;
	}
	if (m_isActive == false)
	{
		lc.mp_light->m_intensity = 0.f;
	}
}

void Flashlight::SwitchLight()
{
	LightComponent lc = GetComponent<LightComponent>();
	int val = m_isActive ? m_maxIntensity : 0.f;
	lc.mp_light->m_intensity = val;
	m_isActive = !m_isActive;
	if (m_isActive == true)
		m_batteryLevel.Resume();
	else
		m_batteryLevel.Pause();
}

void Flashlight::StrokingLight(float dt)
{

	float timeRemaining = (m_batteryLevel.GetProgress() / m_batteryLevel.GetTargetTime()) * 100.f;

	if (timeRemaining <= 30.f)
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
}


#pragma once
class DigiCodeObject : public GameObject
{
	UIObject* mp_codeinterface;

	std::string m_CodeValues;
	std::string m_Code;

	int m_actualcode = 0;

	bool m_isSolved = false;
	
	UnMap<int, GameObject* > m_buttons;
public:
	bool m_isActiveCode = false;

	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void InitCode(std::string code);
};


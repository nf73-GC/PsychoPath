#pragma once

namespace nam
{
	struct ButtonState
	{
		bool m_current = false;
		bool m_previous = false;
	};

	enum KeyButton
	{
		A,
		B,
		X,
		Y,
		LB,
		RB,
		Back,
		Start,
		LThumb,
		RThumb,
		DPadUp,
		DPadDown,
		DPadLeft,
		DPadRight,

		COUNT
	};

    class GamePad
    {
		ButtonState m_buttons[(int)KeyButton::COUNT];

        //Left Stick
		float m_lx = 0.f;
        float m_ly = 0.f;

		//Right Stick
		float m_rx = 0.f;
		float m_ry = 0.f;

		//Triggers
        float m_lt = 0.f;
        float m_rt = 0.f;

		int m_id = 0;
		float m_deadZone = 0.25f;

		bool m_isConnected = false;
    public:
        bool IsButton(KeyButton b);
        bool IsButtonDown(KeyButton b);
        bool IsButtonUp(KeyButton b);

		float GetLeftStickX() const;
		float GetLeftStickY() const;

		float GetRightStickX() const;
		float GetRightStickY() const;

		float GetRightTrigger() const;
		float GetLeftTrigger() const;
		
		const bool IsConnected() const;
	private:
		GamePad(int id);
		void Update();

		friend class Input;
    };
}

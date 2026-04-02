#pragma once

//PLAYER
constexpr float PLAYER_SPEED = 2.f;
constexpr float PLAYER_RUN_SPEED = PLAYER_SPEED * 2.f;
constexpr float PLAYER_RUN_LIMIT = 10.f;
constexpr float PLAYER_SLIDE_DURATION = 0.75f;
constexpr float PLAYER_PAUSE_BETWEEN_SLIDE = 2.5f;


//FLASHLIGHT
constexpr float MAX_INTENSITY = 1.f;
constexpr float MAX_BATTERY = 120.f;
constexpr float BATTERY_PAUSE_BETWEEN_STROKING = 5.f;

//UI 											
	//FOR SPRINT BAR RATIO X :
	/*float targetFinalWidth = 550.0f;
	float baseRectWidth = 100.0f;
	float scaleToReachTarget = targetFinalWidth / baseRectWidth;      
	float sprintBarRatioX = scaleToReachTarget / 1920.0f;*/ 
constexpr float SPRINT_BAR_RECT_RATIO_X = 0.00286458340f;
constexpr float SPRINT_BAR_RATIO_X = 0.002604166666f;


constexpr float XM_PIDIV6 = 0.523598f;



#ifndef PCH_H
#define PCH_H

//lib

#pragma comment(lib, "../../ide/nam_engine/x64/Debug/nam_engine.lib")
#include <FrameworkEngine.h>

using namespace nam;
using namespace DirectX;

enum class TagMaterial : size
{
	_METAL,
};

enum class TagTexture : size
{
	_Wall,
	_Floor,
};

enum class TagCollision : size
{
	_Decor,
};

enum class TagObject : size
{
	_Player,
	_Camera,
	_Floor,
};

enum class TagScene : size
{
	_Main
};

#include "Camera.h"
#include "Player.h"
#include "Flashlight.h"

//PlayerConditions

//---DEFINES---//

//PLAYER
#define PLAYER_SPEED 2.f
#define PLAYER_SPRINT_SPEED PLAYER_SPEED * 2.f

#define PLAYER_SPRINT_LIMIT 10.f
#define PLAYER_SLIDE_DURATION 0.75f
#define PLAYER_DURATION_BEFORE_SLIDE 2.5f

//FLASHLIGHT
#define MAX_INTENSITY 1.f
#define MAX_BATTERY 10.f
#define PAUSE_BATTERY_STROKING MAX_BATTERY * 0.05f

#endif  
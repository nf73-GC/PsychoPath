#ifndef PCH_H
#define PCH_H

//lib

#pragma comment(lib, "../../ide/nam_engine/x64/Debug/nam_engine.lib")
#include <FrameworkEngine.h>
#include <CollisionInfo.h>

using namespace nam;
using namespace DirectX;

enum class TagMaterial : size
{
	_METAL,
	_MONSTER,
};

enum class TagTexture : size
{
	_FontSen,
	_FontSpooky,
	_Wall,
	_Floor,
	_Mogwai,
	_Wood,
	_Inventory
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
	_WallPaper,
	_WallIsolate,

	_NoiseEmitter,
	_Monster,

	_Box,
};

enum class TagScene : size
{
	_Main,
	_Inventory
};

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
#define MAX_BATTERY 120.f
#define PAUSE_BATTERY_STROKING 5.f

#include "FrameworkGame.h"

#endif  
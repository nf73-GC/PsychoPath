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
	_Inventory,
	_SprintBar,
	_BatteryCharge
};

enum class TagCollision : size
{
	_Decor,
};

enum class TagObject : size
{
	_Player,
	_Flashlight,
	_Camera,
	_Floor,
	_WallPaper,
	_WallIsolate,

	_NoiseEmitter,
	_Monster,

	_Box,

	_Locker,
	_Battery,

	_ClimbObject,

	_Trigger_Start_Climb_Left_Side,
	_Trigger_Start_Climb_Right_Side,

	_Trigger_Finish_Climb_Left_Side,
	_Trigger_Finish_Climb_Right_Side
};

enum class TagScene : size
{
	_Main,
	_Inventory
};

#include "FrameworkGame.h"

#endif  
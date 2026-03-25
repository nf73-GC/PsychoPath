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
	_Wall,
	_Floor,
	_Mogwai,
	_Wood,
	_SprintBar,


	//Index for battery
	_BatteryCharge00 = 10,
	_BatteryCharge01 = 11,
	_BatteryCharge02 = 12,
	_BatteryCharge03 = 13,
	_BatteryCharge04 = 14,
	_BatteryCharge05=  15,
	_BatteryCharge06 = 16,
	_BatteryCharge07 = 17,
	_BatteryCharge08 = 18,
	_BatteryCharge09 = 19,
	_BatteryCharge10 = 20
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
	_Main
};

//PlayerConditions



#include "FrameworkGame.h"

#endif  
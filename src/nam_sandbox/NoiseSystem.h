#pragma once
#include <ISystem.h>

//System used to make React the Monster to Sounds

struct NoiseSystem : public ISystem
{
	int m_monsterTag = -1;

public:
	void SetMonsterTag(int tag);

	void Update(Ecs& ecs) override;
};


#pragma once
#include <GameObject.h>

class Collectible : public GameObject
{
public:
	bool m_canUse = false;

private:
	std::string m_description = "";
public:
	void SetProperties(std::string name, std::string description, bool canUse);

	void OnInit() override;
	void OnStart() override;
	void OnUpdate() override;
	void OnEnd() override;
	
	void OnCollision(u32 self, u32 other, const CollisionInfo& collisionInfo) override;
	void OnDestroy() override;

	virtual void OnUse() { Print("Using"); };
	virtual void OnCheck() { Print(m_description.c_str()); };
};


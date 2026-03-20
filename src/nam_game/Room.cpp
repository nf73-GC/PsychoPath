#include "pch.h"
#include "Room.h"

Room::Room(Scene* p_owner)
{
	mp_owner = p_owner;
}

Room::~Room()
{
	UnLoad();
}

void Room::UnLoad()
{
	for (GameObject* p_go : m_roomObjects)
	{
		p_go->Destroy();
	}

	m_roomObjects.clear();
}

void Room::Activate()
{
	for (GameObject* p_go : m_roomObjects)
	{
		p_go->SetActive(true);
	}
}

void Room::Desactivate()
{
	for (GameObject* p_go : m_roomObjects)
	{
		p_go->SetActive(false);
	}
}

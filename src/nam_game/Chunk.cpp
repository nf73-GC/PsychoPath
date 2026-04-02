#include "pch.h"
#include "Chunk.h"

#include "Room.h"

Chunk::Chunk(Scene* p_owner)
{
	mp_owner = p_owner;
	m_chunkMinIndex = {};
	m_chunkMaxIndex = {};
}

Chunk::~Chunk()
{
	UnLoad();
}

void Chunk::UnLoad()
{
	for (auto& [tag, room] : m_rooms)
	{
		delete room;
	}

	m_rooms.clear();
}

Room* Chunk::AddRoom(size tag, Room* p_room)
{
	auto it = m_rooms.find(tag);

	if (it != m_rooms.end())
	{
		_ASSERT(false && "A Room has already this tag");
		return nullptr;
	}

	m_rooms[tag] = p_room;

	return p_room;
}

void Chunk::SetActive(bool state)
{
	for (auto& [key, room] : m_rooms)
	{
		state ? room->Activate() : room->Desactivate();
	}
}

void Chunk::ActivateRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
	{
		_ASSERT(false && "ActivateRoom() -> RoomTag not found !");
		return;
	}

	it->second->Activate();
}

void Chunk::DesactivateRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
	{
		_ASSERT(false && "DesactivateRoom() -> RoomTag not found !");
		return;
	}

	it->second->Desactivate();
}

void Chunk::ToggleRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
	{
		_ASSERT(false && "DesactivateRoom() -> RoomTag not found !");
		return;
	}

	Room* p_room = it->second;

	if (p_room->m_isActive)
		p_room->Desactivate();
	else
		p_room->Activate();
}

Room* Chunk::GetRoom(size roomTag)
{
	auto it = m_rooms.find(roomTag);

	if (it == m_rooms.end())
		return nullptr;

	return it->second;
}

UnMap<size, Room*>& Chunk::GetAllRooms()
{
	
	return m_rooms;
}

void Chunk::SetChunkIndex(GameObject* p_go)
{
	
	
	XMVECTOR minBounds = XMLoadFloat3(&p_go->GetComponent<MeshRendererComponent>().mp_mesh->m_minBounds);

	XMVECTOR maxBounds = XMLoadFloat3(&p_go->GetComponent<MeshRendererComponent>().mp_mesh->m_maxBounds);

	XMFLOAT3 position = p_go->mp_transform->GetWorldPosition();
	XMVECTOR center = XMLoadFloat3(&position);

	XMVECTOR goMin = center + minBounds;
	XMFLOAT3 goMinValue;
	XMStoreFloat3(&goMinValue, goMin);

	XMVECTOR goMax = center + maxBounds;
	XMFLOAT3 goMaxValue;
	XMStoreFloat3(&goMaxValue, goMax);

	Print("x : ", position.x, " z : ", position.z);

	if (goMinValue.x < m_chunkMinIndex.x)
		m_chunkMinIndex.x = goMinValue.x;
	if (goMinValue.z < m_chunkMinIndex.z)
		m_chunkMinIndex.z = goMinValue.z;

	if (goMaxValue.x > m_chunkMaxIndex.x)
		m_chunkMaxIndex.x = goMaxValue.x;
	if (goMaxValue.z > m_chunkMaxIndex.z)
		m_chunkMaxIndex.z = goMaxValue.z;

}

const size Chunk::GetRoomsCount() const
{
	return m_rooms.size();
}

const XMFLOAT3& Chunk::GetchunkMinIndex() const
{
	return m_chunkMinIndex;
}

const XMFLOAT3& Chunk::GetchunkMaxIndex() const
{
	return m_chunkMaxIndex;
}

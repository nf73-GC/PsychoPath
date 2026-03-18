#include "pch.h"
#include "PathFindingComponent.h"


namespace nam
{
	void PathFindingComponent::SetGrid(Grid* grid)
	{
		m_Grid = grid;
	}

	void PathFindingComponent::setPatrol(bool choice)
	{
		m_IsInPatrol = choice;
	}

	void PathFindingComponent::SetCheckPoint(size_t floor, size_t col, size_t row)
	{
		m_CheckPoint = m_Grid->GetNode(floor, col, row);

	}

	bool PathFindingComponent::IsArrived(TransformComponent* transform)
	{
		if (transform->GetWorldPosition().x <= m_CheckPoint->m_Pos.x - 0.5f || transform->GetWorldPosition().x >= m_CheckPoint->m_Pos.x + 0.5f)
			return false;
		if (transform->GetWorldPosition().z <= m_CheckPoint->m_Pos.x - 0.5f || transform->GetWorldPosition().x >= m_CheckPoint->m_Pos.x + 0.5f)
			return false;

		return true;
	}

	void PathFindingComponent::Move(TransformComponent* transform)
	{
		//float dt = CHRONO.GetScaledDeltaTime();

		//if (transform->GetWorldPosition().x <= m_CheckPoint->m_Pos.x - 0.5f )
		//	transform->MoveWorld()
		//else if (transform->GetWorldPosition().x >= m_CheckPoint->m_Pos.x + 0.5f)
			
	}

	void PathFindingComponent::LookToCheckPoint(TransformComponent* transform)
	{
		//XMVECTOR dir = XMLoadFloat3(&transform->GetWorldPosition());
		//dir
	}

	Node* PathFindingComponent::GetCheckPoint()
	{
		return m_CheckPoint;
	}

}
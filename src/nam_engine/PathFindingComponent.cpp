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
		return Maths::XMFLOAT3IsEqual(transform->GetWorldPosition(),m_CheckPoint->m_Pos);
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
		transform->LookToWorld(Maths::GetDirection(transform->GetWorldPosition(), m_CheckPoint->m_Pos));
	}

	Node* PathFindingComponent::GetCheckPoint()
	{
		return m_CheckPoint;
	}

}
#include "pch.h"
#include "PathFindingComponent.h"


namespace nam
{
	void PathFindingComponent::InitPathfinding(Grid* grid, int id)
	{
		m_Grid = grid;
		m_ID = id;
	}

	void PathFindingComponent::setPatrol(bool choice)
	{
		m_IsInPatrol = choice;
	}

	void PathFindingComponent::SetStartPosition(size_t floor, size_t col, size_t row)
	{
		Node * n = m_Grid->GetNode(floor, col, row);
		n->m_ID = m_ID;
	}

	void PathFindingComponent::SetCheckPoint(size_t floor, size_t col, size_t row)
	{
		m_CheckPoint = m_Grid->GetNode(floor, col, row);

	}

	bool PathFindingComponent::IsArrived(TransformComponent& transform)
	{
		return Maths::XMFLOAT3IsEqual(transform.GetWorldPosition(),m_CheckPoint->m_Pos);
	}

	void PathFindingComponent::LookToCheckPoint(TransformComponent& transform)
	{
		transform.LookToWorld(Maths::GetDirection(transform.GetWorldPosition(), m_CheckPoint->m_Pos));
	}

	Node* PathFindingComponent::GetCheckPoint()
	{
		return m_CheckPoint;
	}

}
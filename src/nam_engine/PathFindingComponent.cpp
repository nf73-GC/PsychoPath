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

	void PathFindingComponent::StartNewCheckpoint()
	{

		m_PosToGo = m_Grid->GetCheckpoint();
			m_Pathfinder.InitEndNode(m_PosToGo);

		m_Pathfinder.FindPath(m_Position);
		m_Path = m_Pathfinder.GetPathNodes();

		if (!m_Path.empty())
			GoToNextPath();
	}

	void PathFindingComponent::SetStartPosition(size_t floor, size_t col, size_t row)
	{
		Node * n = m_Grid->GetNode(floor, col, row);
		n->m_ID = m_ID;
		m_Position = n;
		StartNewCheckpoint();
		GoToNextPath();
	}

	void PathFindingComponent::SetPosition(size_t floor, size_t col, size_t row)
	{
		m_Position = m_Grid->GetNode(floor, col, row);

	}

	void PathFindingComponent::GoToNextPath()
	{
		m_PosToGo = m_Path.back();
		m_Path.pop_back();
	}

	bool PathFindingComponent::SetNewPosition()
	{
		if (!m_Grid->UpdateNodePosition(m_Position->m_Data, m_Position, m_PosToGo))
			return false;
		else
		{
			m_Position = m_PosToGo;
			return true;
		}
	}

	bool PathFindingComponent::IsArrived(TransformComponent& transform)
	{
		XMFLOAT3 pos = transform.GetWorldPosition();
		pos.y = 0;
		return Maths::XMFLOAT3IsEqual(pos,m_PosToGo->m_Pos,0.50f);
	}

	void PathFindingComponent::LookToCheckPoint(TransformComponent& transform)
	{
		XMFLOAT3 dir = Maths::GetDirection(transform.GetWorldPosition(), m_PosToGo->m_Pos);
		dir.y = 0;
		XMStoreFloat3(&dir, XMVector3Normalize(XMLoadFloat3(&dir)));

		transform.LookToWorld(dir);
	}

	

}
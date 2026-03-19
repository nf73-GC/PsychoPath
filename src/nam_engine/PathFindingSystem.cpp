#include "pch.h"
#include "PathFindingSystem.h"



namespace nam
{
	void PathFindingSystem::Update(Ecs& ecs)
	{
		ecs.ForEach<PathFindingComponent, TransformComponent>(
			[&](u32 e, PathFindingComponent& c, TransformComponent& t)
			{
				if (!c.IsArrived(t))
					t.MoveWorld(2 * CHRONO.GetScaledDeltaTime(), LocalAxis::_Forward);

				Node* n = c.m_Grid->GetNodesFromChar(c.data);

				if (!c.m_Grid->UpdateNodePosition(c.data, n, c.m_CheckPoint))
						c.m_Pathfinder.FindPath(n);
				else
				{
					if (c.m_Path.empty())
					{
						c.m_Pathfinder.InitEndNode(c.GetCheckPoint());
						c.m_Pathfinder.FindPath(c.m_CheckPoint);
						c.m_Path = c.m_Pathfinder.GetPathNodes();
					}
					c.m_CheckPoint = c.m_Path.front();
					c.m_Path.pop_front();
					c.LookToCheckPoint(t);
				}
				c.m_Grid->UpdateGrid();
			}
		);
	}
}
#include "pch.h"
#include "PathFindingSystem.h"



namespace nam
{
	void PathFindingSystem::Update(Ecs& ecs)
	{
		ecs.ForEach<PathFindingComponent, TransformComponent>(
			[&](u32 e, PathFindingComponent& c, TransformComponent& t)
			{
			/*	if (c.m_PosToGo == nullptr)
					return;*/
				if (!c.IsArrived(t))
				{
					t.MoveWorld(2 * CHRONO.GetScaledDeltaTime(), LocalAxis::_Forward);
				}
				else
				{
					if (!c.m_Grid->UpdateNodePosition(c.m_Position->m_Data, c.m_Position, c.m_PosToGo))
						c.m_Pathfinder.FindPath(c.m_Position);

					if (c.m_Path.empty())
					{
						c.StartNewCheckpoint();
					}
					else
					{
						c.m_PosToGo = c.m_Path.back();
						c.m_Path.pop_back();
					}
					
				}
				c.LookToCheckPoint(t);
				c.m_Grid->UpdateGrid();
			}
		);
	}
}
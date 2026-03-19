#include "pch.h"
#include "PathFinding.h"
namespace nam
{

    void Node::CalculateTotalCost()
    {
        m_TotalCost = m_DistToStart + m_DistToTarget;
    }

    void Node::ResetData()
    {
        if (m_Data =! ' ')
            return;
        m_CameFrom = nullptr;
        m_DistToStart = 0;
        m_DistToTarget = 0;
        m_TotalCost = 0;
        m_IsVisited = false;
    }

    size_t Grid::GridIndex(size_t row, size_t col, size_t Height, size_t colCount, size_t HeightCount)
    {
        size_t index = row * colCount + col * HeightCount + Height;
        return index;
    }

    size_t Grid::StairIndex(size_t row, size_t col, size_t Height, size_t colCount)
    {
        size_t index = row * colCount + col + Height;
        return index;
    }


    Node* Grid::GetNode(size_t floor,size_t row, size_t col)
    {
        if (VerifyNode(floor, row, col))
            return m_Grid[floor].m_FloorGrid[row][col];
        else
            return nullptr;
    }

    Node* Grid::GetNodesFromID(int id)
    {
        for (Floor& f : m_Grid)
        {
            for (Vector<Node*>& v : f.m_FloorGrid)
            {
                for (Node* n : v)
                {
                    if (n->m_ID == id)
                        return n;
                }
            }
        }
    }

    Node* Grid::GetCheckpoint()
    {
        Vector<Node*> Checkpoints;

        for (Floor& f : m_Grid)
        {
            for (Vector<Node*>& v : f.m_FloorGrid)
            {
                for (Node* n : v)
                {
                    if (!n->m_IsACheckPoint)
                        continue;
                    else if (n->m_IsVisited)
                        continue;
                    else
                        Checkpoints.push_back(n);
                   
                }
            }
        }

        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<> dist(0, Checkpoints.size() - 1);

        return Checkpoints[dist(gen)];
    }

    void Grid::InitGrid(Vector<Vector<std::pair<char, XMFLOAT3>>>& FloorGrid)
    {
        Vector<Vector<Node*>> floor;

        for (Vector<std::pair<char, XMFLOAT3>> v : FloorGrid)
        {
            Vector<Node*> row;
            for (auto pair : v)
            {
                Node* n = new Node;
                n->m_IsWalkable = true;
                n->m_Data = ' ';
                if (pair.first == '|')
                    n->m_IsACheckPoint = true;
                else if (pair.first == '*')
                    n->m_IsWalkable = false;
                else if (pair.first =! ' ')
                    n->m_IsVisited = false;

                n->m_Pos = pair.second;
                row.push_back(n);
            }
            floor.push_back(row);
        }
        InitFloor(floor);
    }

    void Grid::InitFloor(Vector<Vector<Node*>>& gridFloor)
    {
        if (gridFloor.empty())
            return;

        m_Grid.push_back(Floor());

        Floor& floor = m_Grid.back();
        floor.m_FloorGrid = gridFloor;

        InitNeighbor(floor);
    }

    void Grid::InitNeighbor(Floor& floor)
    {
        for (size_t i = 0; i < floor.m_FloorGrid.size(); i++)
        {
            for (size_t j = 0; j < floor.m_FloorGrid[i].size(); j++)
            {
                size_t floorNumber = m_Grid.size() - 1;
                if (VerifyNode(floorNumber, i - 1, j))
                    floor.m_FloorGrid[i][j]->m_Neighbors.push_back(floor.m_FloorGrid[i - 1][j]);
                if (VerifyNode(floorNumber, i + 1, j))
                    floor.m_FloorGrid[i][j]->m_Neighbors.push_back(floor.m_FloorGrid[i + 1][j]);
                if (VerifyNode(floorNumber, i, j - 1))
                    floor.m_FloorGrid[i][j]->m_Neighbors.push_back(floor.m_FloorGrid[i][j - 1]);
                if (VerifyNode(floorNumber, i, j + 1))
                    floor.m_FloorGrid[i][j]->m_Neighbors.push_back(floor.m_FloorGrid[i][j + 1]);

            }
        }
    }

    bool Grid::VerifyNode(size_t floor, size_t row, size_t col)
    {
        if (row < 0 || row > m_Grid[floor].m_FloorGrid.size() -1)
        {
            return false;
        }
        else if (col < 0 || col > m_Grid[floor].m_FloorGrid[row].size()-1)
        {
            return false;
        }
        else
            return true;
    }

    void Grid::UpdateGrid()
    {
        for (Floor& f : m_Grid)
        {
            for (Vector<Node*>& v : f.m_FloorGrid)
            {
                for (Node* n : v)
                {
                    if (n->m_Data == ' ')

                        n->m_IsVisited = false;

                    n->m_CameFrom = nullptr;
                }
            }
        }
    }

    void Grid::ResetGrid()
    {
        for (Floor& f : m_Grid)
        {
            for (Vector<Node*>& v : f.m_FloorGrid)
            {
                for (Node* n : v)
                {
                    n->ResetData();
                }
            }
        }
    }

    bool Grid::UpdateNodePosition(char c, Node* start, Node* end)
    {

        std::cout << "Old position : " << start->m_Pos.x << "  " << start->m_Pos.z << std::endl;
        std::cout << "New position : " << end->m_Pos.x << "  " << end->m_Pos.z << std::endl;

        if (end->m_Data = !' ')
                return false;
        
        start->m_Data = ' ';
        start->m_IsVisited = false;

        end->m_Data = c;
        end->m_IsVisited = true;

        end->m_ID = -1;
        end->m_Data = start->m_Data;
        return true;
    }


    void PathFinding::CalCulateDistanceManatthan(Node* start)
    {

        start->m_DistToTarget = std::abs(start->m_Pos.x - m_End->m_Pos.x)
            + std::abs(start->m_Pos.z - m_End->m_Pos.z)
            + std::abs(start->m_Pos.y - m_End->m_Pos.y);
    }


    void PathFinding::CalculateTotalCost(Node* node)
    {
        node->m_TotalCost = node->m_DistToStart + node->m_DistToTarget;
    }

    void PathFinding::ClearPriorityQueue()
    {
        PrioQueue<Node*, Vector<Node*>, CompareCostCells> empty;
        std::swap(m_PriorityQueue, empty);
    }

    void PathFinding::ClearPath()
    {
        Vector<Node*> empty;
        std::swap(m_Path, empty);
    }

    void PathFinding::CheckNeighbors(Node* currentNode)
    {
        for (Node* n : currentNode->m_Neighbors)
        {
            if (!n->m_IsWalkable)
                continue;
            else if (n->m_IsVisited)
                continue;
            else
            {
                n->m_CameFrom = currentNode;
                n->m_DistToStart = currentNode->m_DistToStart + 1;
                CalCulateDistanceManatthan(n);
                n->CalculateTotalCost();
                m_PriorityQueue.push(n);
                
            }
        }
    }

    PathFinding::~PathFinding()
    {
        ClearPriorityQueue();
        ClearPath();

    }

    void PathFinding::InitEndNode(Node* end)
    {
        
        m_End = end;
    }

    void PathFinding::InitStartNode(Node* start)
    {
        start->m_CameFrom = nullptr;
        start->m_DistToStart = 0;

        CalCulateDistanceManatthan(start);
        CalculateTotalCost(start);

        CheckNeighbors(start);
        m_PriorityQueue.push(start);
    }

    bool PathFinding::FindPath( Node* start)
    {
        ClearPriorityQueue();
        ClearPath();

        InitStartNode(start);

        while (!m_PriorityQueue.empty()) {

            Node* cur = m_PriorityQueue.top(); 
            m_PriorityQueue.pop();

            if (cur->m_IsVisited) 
                continue;

            cur->m_IsVisited = true;

            if (cur == m_End) {
                BuildPathNodes(start);

                return true;
            }

            CheckNeighbors(cur);
        }
        return false;
    }

    void PathFinding::BuildPathNodes(Node* startNode)
    {
        Node* cur = m_End;
        while ( cur != startNode)
        {
            m_Path.push_back(cur);
            cur = cur->m_CameFrom;
        }
    }

    Vector<Node*>& PathFinding::GetPathNodes()
    {
        return m_Path;
    }


}

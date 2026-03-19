#pragma once
#include <queue>
#include <ContainerSequential.h>
#include <ContainerAdapter.h>
#include <string>
namespace nam
{

    struct Node
    {
        XMFLOAT3 m_Pos;

        char m_Data;
        int m_ID = -1;
        bool m_IsWalkable = false;
        bool m_IsVisited = false;
        bool m_IsACheckPoint = false;

        int m_DistToStart = 0;
        int m_DistToTarget = 0;

        int m_TotalCost = 0;

        std::vector<Node*> m_Neighbors;
        Node* m_CameFrom;

        void CalculateTotalCost();
        void ResetData();
    };

    struct CompareCostCells {
        bool operator()(const Node* a, const Node* b) const {
            return a->m_TotalCost > b->m_TotalCost;
        }
    };

    struct Floor
    {
        Vector<Vector<Node*>> m_FloorGrid;
    };

    struct Grid
    {

        Vector<Floor> m_Grid;

        static size_t GridIndex(size_t row, size_t col, size_t height, size_t colCount, size_t heightCount);
        static size_t StairIndex(size_t row, size_t col, size_t height, size_t colCount);

        Node* GetNode(size_t row, size_t col, size_t floor);
        Node* GetNodesFromID(int id);
        Node* GetCheckpoint();

        void InitGrid(Vector<Vector<std::pair<char, XMFLOAT3>>>& FloorGrid);
        void InitFloor(Vector<Vector<Node*>>& gridFloor);
        void InitNeighbor(Floor& floor);
        bool VerifyNode(size_t floor, size_t row, size_t col);

        void UpdateGrid();

        void ResetNodesData();
        bool UpdateNodePosition(char c, Node* start, Node* end);

    };
    class PathFinding
    {
    private:

        PrioQueue<Node*,Vector<Node*>, CompareCostCells> m_PriorityQueue;
        std::deque<Node*> m_Path;
        Node* m_End;

        void CalCulateDistanceManatthan(Node* start);
        void CalculateTotalCost(Node* node);

        void ClearPriorityQueue();
        void ClearPath();

        void CheckNeighbors(Node * currentNode );
    public:
        PathFinding() = default;
        ~PathFinding();

        void InitEndNode(Node* end);
        void InitStartNode(Node* start);
        bool FindPath(Node* start);
        void BuildPathNodes(Node* startNode);
        std::deque<Node*>& GetPathNodes();
    };
}
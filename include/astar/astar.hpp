#ifndef ASTAR_ALGORITHM_HPP
#define ASTAR_ALGORITHM_HPP

#include "graph.hpp"
#include <vector>
#include <memory>
#include <queue>
#include <unordered_map>
#include <functional>
#include <string>

namespace astar {

// A*算法结果
struct PathResult {
    bool success;
    std::vector<int> node_path;    // 节点ID序列
    std::vector<int> edge_path;    // 边ID序列
    double total_cost;
    std::string error_message;
    
    PathResult() : success(false), total_cost(0.0) {}
};

// A*算法实现
class AStar {
public:
    AStar() = default;
    ~AStar() = default;
    
    // 设置启发式函数权重
    void setHeuristicWeight(double weight) { heuristic_weight_ = weight; }
    
    // 查找路径
    PathResult findPath(const Graph& graph, int start_node_id, int goal_node_id);
    
    // 查找路径（通过坐标点）
    PathResult findPath(const Graph& graph, const Point& start, const Point& goal);
    
private:
    // A*节点
    struct AStarNode {
        int node_id;
        double g_score;  // 从起点到当前节点的实际代价
        double f_score;  // g_score + 启发式代价
        
        AStarNode(int id = -1, double g = 0.0, double f = 0.0)
            : node_id(id), g_score(g), f_score(f) {}
        
        // 用于优先队列的比较
        bool operator>(const AStarNode& other) const {
            return f_score > other.f_score;
        }
    };
    
    // 启发式函数（欧几里得距离）
    double heuristic(const Point& a, const Point& b) const {
        return a.distanceTo(b) * heuristic_weight_;
    }
    
    double heuristic_weight_ = 1.0;  // 启发式权重
};

} // namespace astar

#endif // ASTAR_ALGORITHM_HPP
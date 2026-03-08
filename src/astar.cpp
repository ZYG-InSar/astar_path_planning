#include "astar/astar.hpp"
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <string>

namespace astar {

PathResult AStar::findPath(const Graph& graph, int start_node_id, int goal_node_id) {
    PathResult result;
    
    // 检查起点和终点是否存在
    const Node* start_node = graph.getNode(start_node_id);
    const Node* goal_node = graph.getNode(goal_node_id);
    
    if (!start_node) {
        result.error_message = "起点节点不存在";
        return result;
    }
    
    if (!goal_node) {
        result.error_message = "终点节点不存在";
        return result;
    }
    
    if (start_node_id == goal_node_id) {
        result.success = true;
        result.node_path.push_back(start_node_id);
        result.total_cost = 0.0;
        return result;
    }
    
    // 优先队列（最小堆）
    std::priority_queue<AStarNode, std::vector<AStarNode>, std::greater<AStarNode>> open_set;
    
    // 记录每个节点的g_score
    std::unordered_map<int, double> g_scores;
    
    // 记录每个节点的父节点和到达该节点的边
    std::unordered_map<int, int> came_from_node;
    std::unordered_map<int, int> came_from_edge;
    
    // 初始化
    g_scores[start_node_id] = 0.0;
    double h_start = heuristic(start_node->position, goal_node->position);
    open_set.push(AStarNode(start_node_id, 0.0, h_start));
    
    while (!open_set.empty()) {
        AStarNode current = open_set.top();
        open_set.pop();
        
        // 如果到达目标节点
        if (current.node_id == goal_node_id) {
            // 重建路径
            int node_id = goal_node_id;
            while (node_id != start_node_id) {
                result.node_path.push_back(node_id);
                if (came_from_edge.find(node_id) != came_from_edge.end()) {
                    result.edge_path.push_back(came_from_edge[node_id]);
                }
                node_id = came_from_node[node_id];
            }
            result.node_path.push_back(start_node_id);
            
            // 反转路径（从起点到终点）
            std::reverse(result.node_path.begin(), result.node_path.end());
            std::reverse(result.edge_path.begin(), result.edge_path.end());
            
            result.total_cost = g_scores[goal_node_id];
            result.success = true;
            return result;
        }
        
        // 检查当前g_score是否是最优的
        if (current.g_score > g_scores[current.node_id]) {
            continue;
        }
        
        // 遍历邻居边
        const auto& neighbors = graph.getNeighborEdges(current.node_id);
        for (const Edge* edge : neighbors) {
            int neighbor_id = edge->to_node_id;
            const Node* neighbor_node = graph.getNode(neighbor_id);
            
            if (!neighbor_node) {
                continue;
            }
            
            // 计算新的g_score
            double tentative_g_score = current.g_score + edge->cost;
            
            // 如果找到更短的路径
            if (g_scores.find(neighbor_id) == g_scores.end() || 
                tentative_g_score < g_scores[neighbor_id]) {
                
                // 更新路径信息
                came_from_node[neighbor_id] = current.node_id;
                came_from_edge[neighbor_id] = edge->id;
                g_scores[neighbor_id] = tentative_g_score;
                
                // 计算f_score并加入开放集
                double f_score = tentative_g_score + heuristic(neighbor_node->position, goal_node->position);
                open_set.push(AStarNode(neighbor_id, tentative_g_score, f_score));
            }
        }
    }
    
    // 没有找到路径
    result.error_message = "无法找到从起点到终点的路径";
    return result;
}

PathResult AStar::findPath(const Graph& graph, const Point& start, const Point& goal) {
    // 查找最近的节点
    int start_node_id = graph.findNearestNode(start);
    int goal_node_id = graph.findNearestNode(goal);
    
    if (start_node_id == -1) {
        PathResult result;
        result.error_message = "无法找到起点附近的节点";
        return result;
    }
    
    if (goal_node_id == -1) {
        PathResult result;
        result.error_message = "无法找到终点附近的节点";
        return result;
    }
    
    return findPath(graph, start_node_id, goal_node_id);
}

} // namespace astar
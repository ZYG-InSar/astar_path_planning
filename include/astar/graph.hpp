#ifndef ASTAR_GRAPH_HPP
#define ASTAR_GRAPH_HPP

#include <vector>
#include <unordered_map>
#include <memory>
#include <cmath>

namespace astar {

// 坐标点
struct Point {
    double x;
    double y;
    
    Point(double x = 0.0, double y = 0.0) : x(x), y(y) {}
    
    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

// 图节点
struct Node {
    int id;
    Point position;
    
    Node(int id = -1, const Point& pos = Point()) : id(id), position(pos) {}
};

// 边（连接两个节点的道路）
struct Edge {
    int id;
    int from_node_id;
    int to_node_id;
    double length;
    double cost;  // 可以扩展为考虑交通状况、道路等级等的综合成本
    
    Edge(int id = -1, int from = -1, int to = -1, double len = 0.0)
        : id(id), from_node_id(from), to_node_id(to), length(len), cost(len) {}
};

// 图数据结构
class Graph {
public:
    Graph() = default;
    ~Graph() = default;
    
    // 添加节点
    void addNode(const Node& node);
    
    // 添加边
    void addEdge(const Edge& edge);
    
    // 获取节点
    const Node* getNode(int node_id) const;
    
    // 获取边
    const Edge* getEdge(int edge_id) const;
    
    // 获取节点的邻居边
    const std::vector<const Edge*>& getNeighborEdges(int node_id) const;
    
    // 获取所有节点
    const std::unordered_map<int, Node>& getNodes() const { return nodes_; }
    
    // 获取所有边
    const std::unordered_map<int, Edge>& getEdges() const { return edges_; }
    
    // 查找最近节点
    int findNearestNode(const Point& point) const;
    
    // 清空图
    void clear();
    
private:
    std::unordered_map<int, Node> nodes_;
    std::unordered_map<int, Edge> edges_;
    std::unordered_map<int, std::vector<const Edge*>> adjacency_list_;
};

} // namespace astar

#endif // ASTAR_GRAPH_HPP
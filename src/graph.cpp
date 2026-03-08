#include "astar/graph.hpp"
#include <algorithm>
#include <limits>

namespace astar {

void Graph::addNode(const Node& node) {
    nodes_[node.id] = node;
    // 确保邻接表中有该节点的条目
    adjacency_list_[node.id];
}

void Graph::addEdge(const Edge& edge) {
    edges_[edge.id] = edge;
    
    // 添加到邻接表
    adjacency_list_[edge.from_node_id].push_back(&edges_[edge.id]);
    
    // 如果是无向图，添加反向边
    // 注意：这里假设道路是双向的，实际应用中可能需要根据SHP属性判断
    Edge reverse_edge = edge;
    reverse_edge.id = -edge.id;  // 使用负ID表示反向边
    reverse_edge.from_node_id = edge.to_node_id;
    reverse_edge.to_node_id = edge.from_node_id;
    edges_[reverse_edge.id] = reverse_edge;
    adjacency_list_[edge.to_node_id].push_back(&edges_[reverse_edge.id]);
}

const Node* Graph::getNode(int node_id) const {
    auto it = nodes_.find(node_id);
    if (it != nodes_.end()) {
        return &it->second;
    }
    return nullptr;
}

const Edge* Graph::getEdge(int edge_id) const {
    auto it = edges_.find(edge_id);
    if (it != edges_.end()) {
        return &it->second;
    }
    return nullptr;
}

const std::vector<const Edge*>& Graph::getNeighborEdges(int node_id) const {
    static const std::vector<const Edge*> empty_vector;
    
    auto it = adjacency_list_.find(node_id);
    if (it != adjacency_list_.end()) {
        return it->second;
    }
    return empty_vector;
}

int Graph::findNearestNode(const Point& point) const {
    int nearest_id = -1;
    double min_distance = std::numeric_limits<double>::max();
    
    for (const auto& pair : nodes_) {
        double dist = point.distanceTo(pair.second.position);
        if (dist < min_distance) {
            min_distance = dist;
            nearest_id = pair.first;
        }
    }
    
    return nearest_id;
}

void Graph::clear() {
    nodes_.clear();
    edges_.clear();
    adjacency_list_.clear();
}

} // namespace astar
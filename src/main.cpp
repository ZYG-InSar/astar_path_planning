#include "astar/graph.hpp"
#include "astar/astar.hpp"
#include "astar/shp_reader.hpp"
#include <iostream>
#include <iomanip>
#include <memory>
#include <fstream>
#include <string>

// 生成示例数据
void generateSampleData(const std::string& output_path) {
    std::ofstream file(output_path);
    if (!file.is_open()) {
        std::cerr << "无法创建示例数据文件: " << output_path << std::endl;
        return;
    }
    
    file << "# A*路径规划示例数据\n";
    file << "# 格式:\n";
    file << "# NODE, id, x, y\n";
    file << "# EDGE, id, from_node_id, to_node_id, length\n\n";
    
    // 创建网格状路网
    int grid_size = 5;
    int node_id = 1;
    int edge_id = 1;
    
    // 生成节点
    for (int i = 0; i < grid_size; ++i) {
        for (int j = 0; j < grid_size; ++j) {
            file << "NODE," << node_id << "," << i * 100.0 << "," << j * 100.0 << "\n";
            node_id++;
        }
    }
    
    // 生成水平边
    for (int i = 0; i < grid_size; ++i) {
        for (int j = 0; j < grid_size - 1; ++j) {
            int from = i * grid_size + j + 1;
            int to = from + 1;
            file << "EDGE," << edge_id << "," << from << "," << to << ",100.0\n";
            edge_id++;
        }
    }
    
    // 生成垂直边
    for (int i = 0; i < grid_size - 1; ++i) {
        for (int j = 0; j < grid_size; ++j) {
            int from = i * grid_size + j + 1;
            int to = from + grid_size;
            file << "EDGE," << edge_id << "," << from << "," << to << ",100.0\n";
            edge_id++;
        }
    }
    
    file.close();
    std::cout << "已生成示例数据到: " << output_path << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "=== A*路径规划算法演示 ===\n" << std::endl;
    
    // 检查参数
    std::string data_file;
    if (argc > 1) {
        data_file = argv[1];
    } else {
        data_file = "data/sample_network.csv";
        std::cout << "未指定数据文件，使用默认示例数据。" << std::endl;
    }
    
    // 如果文件不存在，生成示例数据
    std::ifstream test_file(data_file);
    if (!test_file.good()) {
        std::cout << "数据文件不存在，生成示例数据..." << std::endl;
        generateSampleData(data_file);
    }
    test_file.close();
    
    // 创建图
    astar::Graph graph;
    
    // 读取数据
    astar::ShpReader reader;
    std::cout << "正在读取数据文件: " << data_file << std::endl;
    
    if (!reader.read(data_file, graph)) {
        std::cerr << "读取数据失败: " << reader.getErrorMessage() << std::endl;
        return 1;
    }
    
    std::cout << "数据读取成功!" << std::endl;
    std::cout << "节点数量: " << graph.getNodes().size() << std::endl;
    std::cout << "边数量: " << graph.getEdges().size() << std::endl;
    
    // 创建A*算法实例
    astar::AStar astar;
    
    // 设置测试起点和终点
    astar::Point start_point(50.0, 50.0);   // 靠近节点1
    astar::Point goal_point(350.0, 350.0);  // 靠近节点19
    
    std::cout << "\n查找路径从 (" << start_point.x << ", " << start_point.y 
              << ") 到 (" << goal_point.x << ", " << goal_point.y << ")" << std::endl;
    
    // 查找路径
    astar::PathResult result = astar.findPath(graph, start_point, goal_point);
    
    // 显示结果
    if (result.success) {
        std::cout << "\n✓ 路径查找成功!" << std::endl;
        std::cout << "总代价: " << std::fixed << std::setprecision(2) << result.total_cost << std::endl;
        
        std::cout << "\n节点路径 (" << result.node_path.size() << " 个节点):" << std::endl;
        for (size_t i = 0; i < result.node_path.size(); ++i) {
            const astar::Node* node = graph.getNode(result.node_path[i]);
            if (node) {
                std::cout << "  " << (i + 1) << ". 节点 " << node->id 
                          << " (" << node->position.x << ", " << node->position.y << ")" << std::endl;
            }
        }
        
        if (!result.edge_path.empty()) {
            std::cout << "\n边路径 (" << result.edge_path.size() << " 条边):" << std::endl;
            for (size_t i = 0; i < result.edge_path.size(); ++i) {
                const astar::Edge* edge = graph.getEdge(result.edge_path[i]);
                if (edge) {
                    std::cout << "  " << (i + 1) << ". 边 " << edge->id 
                              << " (从 " << edge->from_node_id << " 到 " << edge->to_node_id 
                              << ", 长度: " << edge->length << ")" << std::endl;
                }
            }
        }
    } else {
        std::cout << "\n✗ 路径查找失败: " << result.error_message << std::endl;
    }
    
    // 交互式测试
    std::cout << "\n=== 交互式测试 ===" << std::endl;
    std::cout << "输入起点坐标 (x y): ";
    
    double start_x, start_y, goal_x, goal_y;
    if (std::cin >> start_x >> start_y) {
        std::cout << "输入终点坐标 (x y): ";
        if (std::cin >> goal_x >> goal_y) {
            astar::Point user_start(start_x, start_y);
            astar::Point user_goal(goal_x, goal_y);
            
            std::cout << "\n查找路径从 (" << user_start.x << ", " << user_start.y 
                      << ") 到 (" << user_goal.x << ", " << user_goal.y << ")" << std::endl;
            
            astar::PathResult user_result = astar.findPath(graph, user_start, user_goal);
            
            if (user_result.success) {
                std::cout << "✓ 路径查找成功!" << std::endl;
                std::cout << "总代价: " << std::fixed << std::setprecision(2) << user_result.total_cost << std::endl;
                std::cout << "经过 " << user_result.node_path.size() << " 个节点" << std::endl;
            } else {
                std::cout << "✗ 路径查找失败: " << user_result.error_message << std::endl;
            }
        }
    }
    
    std::cout << "\n=== 程序结束 ===" << std::endl;
    return 0;
}
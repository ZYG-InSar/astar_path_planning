#include "astar/shp_reader.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>

#ifdef HAVE_GDAL
#include <gdal.h>
#include <ogrsf_frmts.h>
#include <ogr_geometry.h>
#endif

namespace astar {

ShpReader::ShpReader() : dataset_(nullptr) {
#ifdef HAVE_GDAL
    GDALAllRegister();
#endif
}

ShpReader::~ShpReader() {
#ifdef HAVE_GDAL
    if (dataset_) {
        GDALClose(dataset_);
        dataset_ = nullptr;
    }
#endif
}

namespace {
    // 从CSV文件读取数据的辅助函数
    bool readFromCSV(const std::string& file_path, Graph& graph, std::string& error_message) {
        std::ifstream file(file_path);
        if (!file.is_open()) {
            error_message = "无法打开文件: " + file_path;
            return false;
        }
        
        std::string line;
        int line_num = 0;
        int node_id = 1;
        int edge_id = 1;
        
        while (std::getline(file, line)) {
            line_num++;
            
            // 跳过空行和注释
            if (line.empty() || line[0] == '#') {
                continue;
            }
            
            std::istringstream iss(line);
            std::string token;
            std::vector<std::string> tokens;
            
            while (std::getline(iss, token, ',')) {
                // 去除引号
                if (!token.empty() && token.front() == '"' && token.back() == '"') {
                    token = token.substr(1, token.size() - 2);
                }
                tokens.push_back(token);
            }
            
            if (tokens.size() < 2) {
                continue;
            }
            
            // 判断是节点还是边
            if (tokens[0] == "NODE" && tokens.size() >= 4) {
                // 格式: NODE, id, x, y
                try {
                    int id = std::stoi(tokens[1]);
                    double x = std::stod(tokens[2]);
                    double y = std::stod(tokens[3]);
                    
                    Node node(id, Point(x, y));
                    graph.addNode(node);
                } catch (const std::exception& e) {
                    std::cerr << "第 " << line_num << " 行解析错误: " << e.what() << std::endl;
                }
            } else if (tokens[0] == "EDGE" && tokens.size() >= 5) {
                // 格式: EDGE, id, from, to, length
                try {
                    int id = std::stoi(tokens[1]);
                    int from = std::stoi(tokens[2]);
                    int to = std::stoi(tokens[3]);
                    double length = std::stod(tokens[4]);
                    
                    Edge edge(id, from, to, length);
                    graph.addEdge(edge);
                } catch (const std::exception& e) {
                    std::cerr << "第 " << line_num << " 行解析错误: " << e.what() << std::endl;
                }
            }
        }
        
        file.close();
        
        if (graph.getNodes().empty()) {
            error_message = "文件中没有找到有效的节点数据";
            return false;
        }
        
        return true;
    }
    
#ifdef HAVE_GDAL
    // 从SHP文件读取数据的辅助函数
    bool readFromSHP(const std::string& file_path, Graph& graph, std::string& error_message) {
        GDALDataset* dataset = (GDALDataset*)GDALOpenEx(file_path.c_str(), GDAL_OF_VECTOR, NULL, NULL, NULL);
        if (!dataset) {
            error_message = "无法打开SHP文件: " + file_path;
            return false;
        }
        
        OGRLayer* layer = dataset->GetLayer(0);
        if (!layer) {
            error_message = "SHP文件中没有图层";
            GDALClose(dataset);
            return false;
        }
        
        std::cout << "读取SHP文件: " << file_path << std::endl;
        std::cout << "图层: " << layer->GetName() << std::endl;
        std::cout << "要素数量: " << layer->GetFeatureCount() << std::endl;
        
        // 节点和边映射
        std::map<std::pair<double, double>, int> point_to_node;
        int node_id = 1;
        int edge_id = 1;
        
        layer->ResetReading();
        OGRFeature* feature;
        
        while ((feature = layer->GetNextFeature()) != NULL) {
            OGRGeometry* geometry = feature->GetGeometryRef();
            if (!geometry) {
                OGRFeature::DestroyFeature(feature);
                continue;
            }
            
            OGRwkbGeometryType geom_type = geometry->getGeometryType();
            
            // 处理线要素
            if (geom_type == wkbLineString || geom_type == wkbLineString25D) {
                OGRLineString* line = (OGRLineString*)geometry;
                int point_count = line->getNumPoints();
                
                if (point_count < 2) {
                    OGRFeature::DestroyFeature(feature);
                    continue;
                }
                
                // 处理线的每个线段
                for (int i = 0; i < point_count - 1; i++) {
                    OGRPoint point1, point2;
                    line->getPoint(i, &point1);
                    line->getPoint(i + 1, &point2);
                    double x1 = point1.getX();
                    double y1 = point1.getY();
                    double x2 = point2.getX();
                    double y2 = point2.getY();
                    
                    // 查找或创建起点节点
                    auto key1 = std::make_pair(x1, y1);
                    int from_node_id;
                    if (point_to_node.find(key1) != point_to_node.end()) {
                        from_node_id = point_to_node[key1];
                    } else {
                        from_node_id = node_id;
                        graph.addNode(Node(node_id, Point(x1, y1)));
                        point_to_node[key1] = node_id;
                        node_id++;
                    }
                    
                    // 查找或创建终点节点
                    auto key2 = std::make_pair(x2, y2);
                    int to_node_id;
                    if (point_to_node.find(key2) != point_to_node.end()) {
                        to_node_id = point_to_node[key2];
                    } else {
                        to_node_id = node_id;
                        graph.addNode(Node(node_id, Point(x2, y2)));
                        point_to_node[key2] = node_id;
                        node_id++;
                    }
                    
                    // 计算线段长度
                    double length = std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
                    
                    // 添加边
                    graph.addEdge(Edge(edge_id, from_node_id, to_node_id, length));
                    edge_id++;
                }
            }
            
            OGRFeature::DestroyFeature(feature);
        }
        
        GDALClose(dataset);
        
        if (graph.getNodes().empty()) {
            error_message = "SHP文件中没有找到有效的线要素";
            return false;
        }
        
        std::cout << "从SHP文件读取: " << (node_id - 1) << " 个节点, " << (edge_id - 1) << " 条边" << std::endl;
        return true;
    }
#endif
} // anonymous namespace

bool ShpReader::read(const std::string& shp_file_path, Graph& graph) {
    // 清空图
    graph.clear();
    
    // 检查文件扩展名
    size_t dot_pos = shp_file_path.find_last_of(".");
    if (dot_pos == std::string::npos) {
        error_message_ = "无效的文件名: " + shp_file_path;
        return false;
    }
    
    std::string extension = shp_file_path.substr(dot_pos + 1);
    
    if (extension == "csv" || extension == "txt") {
        // 从CSV/TXT文件读取
        return readFromCSV(shp_file_path, graph, error_message_);
    } else if (extension == "shp") {
#ifdef HAVE_GDAL
        // 从SHP文件读取
        return readFromSHP(shp_file_path, graph, error_message_);
#else
        error_message_ = "编译时未启用GDAL支持，无法读取SHP文件。";
        return false;
#endif
    } else {
        error_message_ = "不支持的文件格式: " + extension;
        return false;
    }
}

} // namespace astar
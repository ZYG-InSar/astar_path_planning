#ifndef ASTAR_SHP_READER_HPP
#define ASTAR_SHP_READER_HPP

#include "graph.hpp"
#include <string>
#include <memory>

namespace astar {

// SHP文件读取器
class ShpReader {
public:
    ShpReader();
    ~ShpReader();
    
    // 读取SHP文件并构建图
    bool read(const std::string& shp_file_path, Graph& graph);
    
    // 获取错误信息
    std::string getErrorMessage() const { return error_message_; }
    
private:
    // 禁止复制
    ShpReader(const ShpReader&) = delete;
    ShpReader& operator=(const ShpReader&) = delete;
    
    std::string error_message_;
    void* dataset_ = nullptr;  // GDAL数据集指针
};

} // namespace astar

#endif // ASTAR_SHP_READER_HPP
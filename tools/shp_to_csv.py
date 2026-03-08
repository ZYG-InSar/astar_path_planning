#!/usr/bin/env python3
"""
SHP文件转换为CSV格式的简单工具
如果系统没有GDAL，可以使用在线转换工具或QGIS等软件
"""

import sys
import os

def print_usage():
    print("SHP转CSV工具")
    print("用法: python3 shp_to_csv.py <input.shp> <output.csv>")
    print("")
    print("注意: 这个脚本需要GDAL库。如果系统没有安装GDAL，请使用以下方法:")
    print("1. 使用QGIS软件导出为CSV")
    print("2. 使用在线转换工具")
    print("3. 安装GDAL: sudo apt-get install python3-gdal")
    print("")
    print("CSV格式:")
    print("  NODE,id,x,y")
    print("  EDGE,id,from_node_id,to_node_id,length")

def check_gdal():
    try:
        from osgeo import ogr
        return True
    except ImportError:
        return False

def convert_shp_to_csv(shp_file, csv_file):
    """使用GDAL转换SHP文件为CSV格式"""
    try:
        from osgeo import ogr
        import csv
        
        # 打开SHP文件
        driver = ogr.GetDriverByName('ESRI Shapefile')
        data_source = driver.Open(shp_file, 0)
        
        if data_source is None:
            print(f"无法打开SHP文件: {shp_file}")
            return False
        
        layer = data_source.GetLayer()
        
        # 创建CSV文件
        with open(csv_file, 'w', newline='') as f:
            writer = csv.writer(f)
            
            # 写入文件头
            writer.writerow(["# SHP文件转换结果"])
            writer.writerow(["# 格式: TYPE,id,x,y 或 TYPE,id,from,to,length"])
            writer.writerow([])
            
            feature_count = layer.GetFeatureCount()
            print(f"找到 {feature_count} 个要素")
            
            # 处理每个要素
            node_id = 1
            edge_id = 1
            nodes = {}
            edges = []
            
            for feature in layer:
                geometry = feature.GetGeometryRef()
                if geometry:
                    geom_type = geometry.GetGeometryType()
                    
                    # 点要素（节点）
                    if geom_type == ogr.wkbPoint:
                        x = geometry.GetX()
                        y = geometry.GetY()
                        nodes[node_id] = (x, y)
                        writer.writerow(["NODE", node_id, f"{x:.6f}", f"{y:.6f}"])
                        node_id += 1
                    
                    # 线要素（边）
                    elif geom_type == ogr.wkbLineString:
                        points = []
                        for i in range(geometry.GetPointCount()):
                            x, y, _ = geometry.GetPoint(i)
                            points.append((x, y))
                        
                        # 为线的每个线段创建边
                        for i in range(len(points) - 1):
                            x1, y1 = points[i]
                            x2, y2 = points[i + 1]
                            
                            # 计算长度
                            import math
                            length = math.sqrt((x2 - x1)**2 + (y2 - y1)**2)
                            
                            # 查找或创建节点
                            from_node = None
                            to_node = None
                            
                            # 简单查找最近节点（实际应用中需要更精确的匹配）
                            for nid, (nx, ny) in nodes.items():
                                dist1 = math.sqrt((nx - x1)**2 + (ny - y1)**2)
                                dist2 = math.sqrt((nx - x2)**2 + (ny - y2)**2)
                                if dist1 < 1.0:  # 1米容差
                                    from_node = nid
                                if dist2 < 1.0:
                                    to_node = nid
                            
                            # 如果没有找到节点，创建新节点
                            if from_node is None:
                                nodes[node_id] = (x1, y1)
                                writer.writerow(["NODE", node_id, f"{x1:.6f}", f"{y1:.6f}"])
                                from_node = node_id
                                node_id += 1
                            
                            if to_node is None:
                                nodes[node_id] = (x2, y2)
                                writer.writerow(["NODE", node_id, f"{x2:.6f}", f"{y2:.6f}"])
                                to_node = node_id
                                node_id += 1
                            
                            # 写入边
                            writer.writerow(["EDGE", edge_id, from_node, to_node, f"{length:.6f}"])
                            edge_id += 1
        
        print(f"转换完成: {csv_file}")
        print(f"生成 {node_id-1} 个节点, {edge_id-1} 条边")
        return True
        
    except Exception as e:
        print(f"转换失败: {e}")
        return False

def main():
    if len(sys.argv) != 3:
        print_usage()
        sys.exit(1)
    
    shp_file = sys.argv[1]
    csv_file = sys.argv[2]
    
    if not os.path.exists(shp_file):
        print(f"输入文件不存在: {shp_file}")
        sys.exit(1)
    
    if check_gdal():
        print("GDAL库可用，开始转换...")
        if convert_shp_to_csv(shp_file, csv_file):
            print("转换成功!")
        else:
            print("转换失败")
            sys.exit(1)
    else:
        print("GDAL库不可用")
        print_usage()
        
        # 创建示例CSV文件
        print("\n创建示例CSV文件...")
        with open(csv_file, 'w') as f:
            f.write("# 示例路网数据（因为GDAL不可用）\n")
            f.write("# 请使用真实SHP数据替换\n")
            f.write("\n")
            f.write("NODE,1,0.0,0.0\n")
            f.write("NODE,2,100.0,0.0\n")
            f.write("NODE,3,100.0,100.0\n")
            f.write("NODE,4,0.0,100.0\n")
            f.write("EDGE,1,1,2,100.0\n")
            f.write("EDGE,2,2,3,100.0\n")
            f.write("EDGE,3,3,4,100.0\n")
            f.write("EDGE,4,4,1,100.0\n")
        
        print(f"已创建示例文件: {csv_file}")
        print("请使用真实数据替换此文件")

if __name__ == "__main__":
    main()
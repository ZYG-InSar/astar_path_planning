#!/usr/bin/env python3
"""
创建城市路网SHP文件
"""

from osgeo import ogr, osr
import os
import math

def create_city_roads(output_file):
    # 创建数据源
    driver = ogr.GetDriverByName('ESRI Shapefile')
    
    # 如果文件已存在，删除它
    if os.path.exists(output_file):
        driver.DeleteDataSource(output_file)
    
    # 创建数据源
    data_source = driver.CreateDataSource(output_file)
    
    # 创建空间参考（WGS84）
    srs = osr.SpatialReference()
    srs.ImportFromEPSG(4326)
    
    # 创建图层
    layer = data_source.CreateLayer('city_roads', srs, ogr.wkbLineString)
    
    # 创建字段
    field_name = ogr.FieldDefn('name', ogr.OFTString)
    field_name.SetWidth(32)
    layer.CreateField(field_name)
    
    field_type = ogr.FieldDefn('type', ogr.OFTString)
    field_type.SetWidth(16)
    layer.CreateField(field_type)
    
    field_length = ogr.FieldDefn('length', ogr.OFTReal)
    layer.CreateField(field_length)
    
    # 创建网格状城市路网
    roads = []
    grid_size = 6  # 6x6网格
    cell_size = 100  # 每个单元格100米
    
    # 水平道路
    for i in range(grid_size + 1):
        y = i * cell_size
        for j in range(grid_size):
            x1 = j * cell_size
            x2 = (j + 1) * cell_size
            road_name = f"Street_H_{i}_{j}"
            roads.append((road_name, 'street', [(x1, y), (x2, y)]))
    
    # 垂直道路
    for i in range(grid_size + 1):
        x = i * cell_size
        for j in range(grid_size):
            y1 = j * cell_size
            y2 = (j + 1) * cell_size
            road_name = f"Street_V_{i}_{j}"
            roads.append((road_name, 'street', [(x, y1), (x, y2)]))
    
    # 添加几条对角线道路
    diagonals = [
        ("Diagonal_1", 'avenue', [(0, 0), (100, 100), (200, 200), (300, 300), (400, 400), (500, 500)]),
        ("Diagonal_2", 'avenue', [(500, 0), (400, 100), (300, 200), (200, 300), (100, 400), (0, 500)]),
        ("Ring_Road", 'highway', [(0, 0), (500, 0), (500, 500), (0, 500), (0, 0)]),
    ]
    roads.extend(diagonals)
    
    # 添加要素
    for road_name, road_type, points in roads:
        feature = ogr.Feature(layer.GetLayerDefn())
        feature.SetField('name', road_name)
        feature.SetField('type', road_type)
        
        # 计算长度
        length = 0
        for i in range(len(points) - 1):
            x1, y1 = points[i]
            x2, y2 = points[i + 1]
            length += math.sqrt((x2 - x1)**2 + (y2 - y1)**2)
        feature.SetField('length', length)
        
        # 创建几何
        line = ogr.Geometry(ogr.wkbLineString)
        for x, y in points:
            line.AddPoint(x, y)
        
        feature.SetGeometry(line)
        layer.CreateFeature(feature)
        feature = None
    
    # 清理
    data_source = None
    
    print(f"创建了城市路网SHP文件: {output_file}")
    print(f"包含 {len(roads)} 条道路")
    print(f"覆盖区域: 0-{grid_size * cell_size}米 方形区域")

if __name__ == "__main__":
    output_file = "city_roads.shp"
    create_city_roads(output_file)
    
    # 验证文件
    print("\n验证文件:")
    data_source = ogr.Open(output_file)
    if data_source:
        layer = data_source.GetLayer()
        print(f"图层: {layer.GetName()}")
        print(f"要素数量: {layer.GetFeatureCount()}")
        
        # 统计道路类型
        type_count = {}
        layer.ResetReading()
        feature = layer.GetNextFeature()
        while feature:
            road_type = feature.GetField('type')
            type_count[road_type] = type_count.get(road_type, 0) + 1
            feature = layer.GetNextFeature()
        
        print("道路类型统计:")
        for road_type, count in type_count.items():
            print(f"  {road_type}: {count} 条")
        
        data_source = None
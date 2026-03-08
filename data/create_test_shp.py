#!/usr/bin/env python3
"""
创建测试SHP文件
"""

from osgeo import ogr, osr
import os

def create_test_shp(output_file):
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
    layer = data_source.CreateLayer('roads', srs, ogr.wkbLineString)
    
    # 创建字段
    field_name = ogr.FieldDefn('name', ogr.OFTString)
    field_name.SetWidth(32)
    layer.CreateField(field_name)
    
    field_length = ogr.FieldDefn('length', ogr.OFTReal)
    layer.CreateField(field_length)
    
    # 定义道路几何
    roads = [
        ('Road1', [(0, 0), (100, 0)]),
        ('Road2', [(100, 0), (100, 100)]),
        ('Road3', [(100, 100), (0, 100)]),
        ('Road4', [(0, 100), (0, 0)]),
        ('Road5', [(50, 50), (150, 50), (150, 150), (50, 150), (50, 50)])
    ]
    
    for road_name, points in roads:
        # 创建要素
        feature = ogr.Feature(layer.GetLayerDefn())
        feature.SetField('name', road_name)
        
        # 计算长度（简单近似）
        length = 0
        for i in range(len(points) - 1):
            x1, y1 = points[i]
            x2, y2 = points[i + 1]
            length += ((x2 - x1)**2 + (y2 - y1)**2)**0.5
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
    
    print(f"创建了测试SHP文件: {output_file}")
    print(f"包含 {len(roads)} 条道路")

if __name__ == "__main__":
    output_file = "test_roads.shp"
    create_test_shp(output_file)
    
    # 验证文件
    print("\n验证文件:")
    data_source = ogr.Open(output_file)
    if data_source:
        layer = data_source.GetLayer()
        print(f"图层: {layer.GetName()}")
        print(f"要素数量: {layer.GetFeatureCount()}")
        data_source = None
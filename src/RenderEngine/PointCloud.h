#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include "PointType.h"

using namespace std;

class PointCloud
{
public:
	vector<PointXYZRGB> points;	//保存点的vector
	unsigned int size;			//点的数量

	PointCloud();
	//读取XYZ格式的点云，颜色默认为(255,255,255)
	void loadXYZFile(string filepath);
	//读取XYZRGB格式的点云
	void loadXYZRGBFile(string filepath);
	//对点云进行归一化
	void normalizeMaxD();
	void normalizeMaxXYZ();
};

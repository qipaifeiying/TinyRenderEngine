#include "PointCloud.h"

PointCloud::PointCloud() {
	size = 0;
}

void PointCloud::loadXYZFile(string filepath) {
	ifstream infile;
	infile.open(filepath, ios::in);
	if (!infile.is_open())
	{
		cout << "read file failed!" << endl;
		return;
	}
	string str;
	//读取有多少点
	while (infile >> str)
	{
		if (str == "element")
		{
			infile >> str;
			if (str == "vertex")
			{
				infile >> str;
				size = stoi(str);
			}
		}
		if (str == "end_header")
		{
			break;
		}
	}
	float position[3];
	unsigned int pointnum = 0;
	std::getline(infile, str);
	//读点的信息
	for (int i = 0; i < size; i++)
	{
		std::getline(infile, str);
		string sstr = "";
		//记录读取数字的数量，每一行只读前6个数据
		int k = 0;
		for (int j = 0; j < str.size(); j++)
		{
			if (str[j] != ' ')
			{
				sstr += str[j];
			}
			else {
				position[k] = stof(sstr);
				k++;
				sstr = "";
			}
			if (k > 2)
			{
				break;
			}
		}
		points.push_back(PointXYZRGB(position[0], position[1], position[2],255,255,255));
		pointnum++;
		if (pointnum == size) {
			break;
		}
	}
}

void PointCloud::loadXYZRGBFile(string filepath) {
	ifstream infile;
	infile.open(filepath, ios::in);
	if (!infile.is_open())
	{
		cout << "读取文件失败" << endl;
		return;
	}
	string str;
	//读取有多少点
	while (infile >> str)
	{
		if (str == "element")
		{
			infile >> str;
			if (str == "vertex")
			{
				infile >> str;
				size = stoi(str);
			}
		}
		if (str == "end_header")
		{
			break;
		}
	}
	float position[3];
	int color[3];
	unsigned int pointnum=0;
	std::getline(infile, str);
	//读点的信息
	for (int i = 0; i < size; i++)
	{
		std::getline(infile, str);
		string sstr = "";
		//记录读取数字的数量，每一行只读前6个数据
		int k = 0;
		for (int j = 0; j < str.size(); j++)
		{
			if (str[j] != ' ')
			{
				sstr += str[j];
			}
			else {
				if (k <= 2) {
					position[k] = stof(sstr);
				}
				else {
					color[k-3] = stoi(sstr);
				}
				k++;
				sstr = "";
			}
			if (k > 5)
			{
				break;
			}
		}
		points.push_back(PointXYZRGB(position[0], position[1], position[2], color[0], color[1], color[2]));
		pointnum++;
		if (pointnum == size) {
			break;
		}
	}
}
void PointCloud::normalizeMaxD() {
	float maxd = 0,d;
	//求xyz上的平均值，以将点云平移到中间
	float sumx = 0, sumy = 0, sumz = 0;
	for (unsigned int i = 0; i < size; i++) {
		sumx += points[i].x;
		sumy += points[i].y;
		sumz += points[i].z;
	}
	float mx = sumx / size, my = sumy / size, mz = sumz / size;

	for (unsigned int i = 0; i < size; i++) {
		points[i].x -= mx;
		points[i].y -= my;
		points[i].z -= mz;
	}
	//求出点云中最大的距离，进行放缩
	for (unsigned int i = 0; i < size; i++)
	{
		d = sqrt(points[i].x * points[i].x + points[i].y * points[i].y + points[i].z * points[i].z);
		if (maxd < d)
		{
			maxd = d;
		}
	}
	for (unsigned int i = 0; i < size; i++) {
		points[i].x /= maxd;
		points[i].y /= maxd;
		points[i].z /= maxd;
	}
}
void PointCloud::normalizeMaxXYZ() {
	float maxx = 0, maxy = 0, maxz = 0;
	for (unsigned int i = 0; i < size; i++)
	{
		if (maxx < points[i].x) {
			maxx = points[i].x;
		}
		if (maxy < points[i].y) {
			maxy = points[i].y;
		}
		if (maxz < points[i].z) {
			maxz = points[i].z;
		}
	}
	for (unsigned int i = 0; i < size; i++) {
		points[i].x /= maxx;
		points[i].y /= maxy;
		points[i].z /= maxz;
	}
}

#pragma once
class PointXYZ
{
public:
	float x, y, z;
	PointXYZ() :x(0), y(0), z(0) {}
};
class PointXYZRGB
{
public:
	float x, y, z;
	int r, g, b;
	PointXYZRGB():x(0),y(0),z(0),r(0),g(0),b(0){}
	PointXYZRGB(float xx,float yy,float zz,int rr,int gg,int bb):x(xx),y(yy),z(zz),r(rr),g(gg),b(bb){}
};


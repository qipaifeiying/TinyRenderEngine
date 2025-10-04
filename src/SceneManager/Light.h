#pragma once
#include <glm/glm.hpp>
#include <string>

enum struct LightType :int {
	DIRECTIONAL,	// 平行光
	POINT,			// 点光源
	SPOT			// 聚光灯
};
// 使用命名空间声明颜色常量，避免重名问题
namespace COLOR {
	const glm::vec3 RED = glm::vec3(1, 0, 0);	//红色
	const glm::vec3 GREEN = glm::vec3(0, 1, 0);	//绿色
	const glm::vec3 BLUE = glm::vec3(0, 0, 1);	//蓝色
	const glm::vec3 WHITE = glm::vec3(1, 1, 1);	//白色
}

//// 使用类的静态成员声明颜色常量，初始化在.cpp文件中
//struct COLOR {
//	static const glm::vec3 RED;
//	static const glm::vec3 WHITE;
//	static const glm::vec3 BLUE;
//};

class Light {
public:
	LightType type;		// 光源类型
	glm::vec3 color;	// 颜色
	float intensity;	// 强度
	std::string name;
	Light(LightType typet,glm::vec3 colort,float intensityt,std::string namet) : 
		type(typet), color(colort), intensity(intensityt),name(namet) {}
	Light(LightType typet) :Light(typet, glm::vec3(1, 1, 1), 1,"light") {}
	Light() = default;

	virtual LightType getType() = 0;
};

class DirectionalLight : public Light {
public:
	glm::vec3 direction; // 方向
	
	DirectionalLight(const glm::vec3& dir, const glm::vec3& col, float inten)
		: direction(dir), Light(LightType::DIRECTIONAL,col,inten,"directionalLight") { }
	DirectionalLight(const glm::vec3& dir, float inten)
		: DirectionalLight(dir,COLOR::WHITE,inten){}
	DirectionalLight(const glm::vec3& dir, const glm::vec3& col)
		: DirectionalLight(dir, col, 1) {
	}
	DirectionalLight(const glm::vec3& dir)
		: DirectionalLight(dir, 1) {
	}
	DirectionalLight() = default;

	LightType getType() { return type; };

};

class PointLight : public Light {
public:
	float range;		// 范围
	glm::vec3 position;	// 位置

	PointLight(glm::vec3 pos, const glm::vec3& col, float inten, float rng)
		:range(rng),position(pos), Light(LightType::POINT, col, inten, "pointLight") { }

	PointLight(glm::vec3 pos,float inten, float rng)
		:PointLight(pos,COLOR::WHITE, inten, rng) {}

	PointLight(glm::vec3 pos,const glm::vec3& col)
		:PointLight(pos,col, 1.0, 1.0) {}

	PointLight(glm::vec3 pos, float inten)
		:PointLight(pos, inten, 1.0) {}
	PointLight(glm::vec3 pos)
		:PointLight(pos, 1.0, 1.0) {
	}
	LightType getType() { return type; };
};

class SpotLight : public Light {
public:
	glm::vec3 direction;	// 方向
	glm::vec3 position;		//位置
	float range;			// 范围
	float spotAngle;		// 聚光角度

	SpotLight(const glm::vec3& dir, const glm::vec3& col, float inten, float rng, float angle)
		: direction(dir), Light(LightType::SPOT,col,inten,"SpotLight"), range(rng), spotAngle(angle) { }
	LightType getType() { return type; };
};
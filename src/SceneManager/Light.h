#include <glm/glm.hpp>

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
protected:
	LightType type;		// 光源类型
	glm::vec3 color;	// 颜色
	float intensity;	// 强度
	uint32_t id;
	Light(LightType typet,glm::vec3 colort,float intensityt) : type(LightType::POINT), color(colort), intensity(intensityt),id(-1) {}
	Light(LightType typet) :Light(typet, glm::vec3(1, 1, 1), 1) {}
	Light() = default;
public:
	const uint32_t& getId()const { return id; }
};

class DirectionalLight : public Light {
	glm::vec3 direction; // 方向
public:
	
	DirectionalLight(const glm::vec3& dir, const glm::vec3& col, float inten)
		: direction(dir), Light(LightType::DIRECTIONAL,col,inten) {}
	DirectionalLight(const glm::vec3& dir, float inten)
		: DirectionalLight(dir,COLOR::WHITE,inten){}
	DirectionalLight(const glm::vec3& dir, const glm::vec3& col)
		: DirectionalLight(dir, col, 1) {
	}
	DirectionalLight(const glm::vec3& dir)
		: DirectionalLight(dir, 1) {
	}
	DirectionalLight() = default;
};

class PointLight : public Light {
	float range;		// 范围
public:
	PointLight(const glm::vec3& col, float inten, float rng)
		:range(rng),Light(LightType::POINT, col, inten) {}
	PointLight(float inten, float rng)
		:PointLight(COLOR::RED, inten, rng) {}
	PointLight(const glm::vec3& col)
		:PointLight(col, 1, 1) {}
};

class SpotLight : public Light {
	glm::vec3 direction;	// 方向
	float range;			// 范围
	float spotAngle;		// 聚光角度
public:
	SpotLight(const glm::vec3& dir, const glm::vec3& col, float inten, float rng, float angle)
		: direction(dir), Light(LightType::SPOT,col,inten), range(rng), spotAngle(angle) {}

};
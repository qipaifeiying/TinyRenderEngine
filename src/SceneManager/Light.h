#include <glm/glm.hpp>
enum struct LightType :int {
	DIRECTIONAL,	// 平行光
	POINT,			// 点光源
	SPOT			// 聚光灯
};

class Light {
public:
	LightType type;		// 光源类型
	glm::vec3 color;	// 颜色
	float intensity;	// 强度
	Light() = default;
	Light(LightType typet,glm::vec3 colort,float intensityt) : type(LightType::POINT), color(colort), intensity(intensityt) {}
};

class DirectionalLight : public Light {
	glm::vec3 direction; // 方向
public:
	DirectionalLight() = default;
	DirectionalLight(const glm::vec3& dir, const glm::vec3& col, float inten)
		: direction(dir), Light(LightType::DIRECTIONAL,col,inten) {}
};

class PointLight : public Light {
	float range;		// 范围
public:
	PointLight(const glm::vec3& col, float inten, float rng)
		:Light(LightType::POINT, col, inten) {}
};

class SpotLight : public Light {
	glm::vec3 direction;	// 方向
	float range;			// 范围
	float spotAngle;		// 聚光角度
public:
	SpotLight(const glm::vec3& dir, const glm::vec3& col, float inten, float rng, float angle)
		: direction(dir), Light(LightType::SPOT,col,inten), range(rng), spotAngle(angle) {}
};
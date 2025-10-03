#pragma once
#include <glad/glad.h>

class RHI {
public:
	void Viewport(int x, int y, int w, int h) { glViewport(x, y, w, h); }
};
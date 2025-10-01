#include "Debug.h"
void CheckGLError(const char* where) {
	GLenum err;
	while ((err = glGetError()) != GL_NO_ERROR) {
		const char* errorStr = "UNKNOWN";
		switch (err) {
		case GL_INVALID_ENUM:      errorStr = "GL_INVALID_ENUM"; break;
		case GL_INVALID_VALUE:     errorStr = "GL_INVALID_VALUE"; break;
		case GL_INVALID_OPERATION: errorStr = "GL_INVALID_OPERATION"; break;
		case GL_OUT_OF_MEMORY:     errorStr = "GL_OUT_OF_MEMORY"; break;
		case GL_INVALID_FRAMEBUFFER_OPERATION: errorStr = "GL_INVALID_FRAMEBUFFER_OPERATION"; break;
		}
		std::cerr << "[OpenGL Error] " << errorStr
			<< " at " << where << std::endl;
	}
}
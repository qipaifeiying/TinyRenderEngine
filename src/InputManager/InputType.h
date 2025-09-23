#pragma once

/*
AUTHOR       : qipaifeiying(NWAFU)
PROJECT      : My Rendering Engine
LICENSE      : This code is licensed under the MIT license (MIT) (http://opensource.org/licenses/MIT)
DATE	     : 2025-9-23
PURPOSE      : 保存鼠标状态的结构体
*/

#include <unordered_map>
#include <SDL3/SDL.h>

// 鼠标状态
struct MouseState {
	int x, y;
	int xoffset, yoffset;
	std::unordered_map<Uint8, bool> mouseButtonStates;
};
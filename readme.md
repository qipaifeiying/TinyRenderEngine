# 介绍
基于OpenGL4.6实现的渲染引擎

项目源码编码为UTF8

# 待办

- [x] 结构调整
- [x] 修改相机控制方案
- [x] 改用SDL3管理窗口
- [ ] 重新设计项目架构
- [x] 模型加载
- [ ] 最小RHI实现，绘制第一个场景
- [x] 场景管理，以model为单位
- [x] 资源管理方式采用全局ID和name
- [ ] 统一顶点属性格式，设置固定格式shader
- [ ] Shader管理
- [ ] 灯光管理
- [ ] 材质
- [ ] 纹理
- [ ] PBR材质
- [ ] 光追渲染管线
- [x] imgui模块
- [ ] 日志 spdlog模块
- [ ] 资源加载异步化

# 功能介绍

1. wasdqe操作相机
2. 鼠标拖拽旋转相机
4. 空格键复位

# 项目结构

应用-》场景-》渲染-》窗口和OpenGL上下文

应用层（Application）→ 场景层（Scene）→ 渲染层（Renderer）→ 资源层（Resources）                

​                                              └——— 输入层（Input）—┘


# 项目结构

## 引擎模块

```
[ Application / Game Layer ]
   ├─ GameLogic / Editor / Script
   └─ 使用 SceneManager 创建对象、控制 RenderManager 渲染
          │
          ▼
[ Engine Layer ]
   ├─ Engine
   │    ├─ 初始化/更新/销毁各模块
   │    └─ 主循环（Update → Render）
   │
   ├─ SceneManager
   │    ├─ SceneObject / Entity
   │    │    ├─ Transform (位置/旋转/缩放)
   │    │    ├─ MeshRef → ResourceManager.Mesh
   │    │    └─ MaterialRef → ResourceManager.Material
   │    ├─ Camera
   │    └─ Light
   │
   ├─ ResourceManager
   │    ├─ Mesh (顶点/索引/法线/UV)
   │    ├─ Material (Shader + 参数)
   │    └─ Texture
   │
   ├─ RenderManager
   │    ├─ 遍历 SceneObjects
   │    ├─ 构建 DrawCall / RenderCommand
   │    └─ 提交 CommandList 到 RHI
   │
   └─ Display/WindowManager
        ├─ 窗口创建/销毁
        └─ 输入事件处理
          │
          ▼
[ RHI Layer ]
   ├─ Buffer (Vertex/Index/Uniform)
   ├─ Texture (GPU纹理)
   ├─ Shader
   ├─ Pipeline (绑定Shader + RenderState + VertexLayout)
   └─ CommandList (绘制命令)
          │
          ▼
[ Platform Layer ]
   ├─ OS API (Win32, Cocoa, X11)
   └─ GPU API (OpenGL, Vulkan, DX12, Metal)

```

## 数据流示意图

```
Application/Game Layer
        ↓
   Engine Layer
   ├── SceneManager → 遍历对象
   ├── ResourceManager → 提供 Mesh/Material/Texture 数据
   ├── RenderManager → 构建 DrawCalls
        ↓
    RHI Layer
   ├── Buffer / Texture / Shader / Pipeline
   └── CommandList → GPU 指令
        ↓
   Platform Layer
   ├── OS API → 窗口、输入
   └── GPU API → 实际提交渲染

```

## 简化数据流

```
ResourceManager (CPU 数据)
          │
   SceneObject 引用 CPU 数据
          │
    RenderManager / MeshGPU
          │ 调用
          ▼
   RHI (Buffer/Texture/Shader)
          │
       GPU API 提交
          ▼
       GPU 渲染
```



## 仓库结构

```
MyRenderingEngine
|-- resources
|   |-- PointCloud          # 点云文件
|   |-- scenes              # Scene description files in JSON format
|   |-- shaders
|   |   |-- computeShaders  # Compute shaders for clustered forward
|   |   |-- OldShaders      # Shaders not currently in use
|   |   `-- currentShaders  # Shaders for the current rendering pipeline
|   `-- skyboxes            # Skyboxes in either cubemap or equirectangular map form
|-- build                   # CMake compile  
|-- include                 # Project header files
|-- libs                    # Check dependencies section for descriptions & links
|   |-- ASSIMP               
|   |-- Dear imgui           
|   |-- Glad 
|   |-- Json c++            
|   |-- GLI 
|   |-- stb_image 
|   `-- SDL2 
|-- modules                 # CMake lib setup scripts
|-- src                     # C++ implementation files
`-- CMakeLists.txt          # CMake build script
```



## 渲染引擎分层

```

[ Application/Game Layer ]

   - 游戏逻辑 / 编辑器 / 脚本

[ Engine Layer ]

   - Engine (统一入口)
   - SceneManager (场景管理：对象、相机、灯光)
   - RenderManager (渲染调度：负责把场景绘制出来)
   - ResourceManager (资源管理：模型、材质、纹理)
   - Display/WindowManager (窗口系统 / 输入输出)

[ Render Hardware Interface (RHI) Layer ]

   - Buffer / Texture / Shader / Pipeline / CommandList

[ Platform Layer ]

   - OS API (Win32, Cocoa, X11)
   - GPU API (OpenGL, Vulkan, DX12, Metal)
```
## RenderEngine vs RenderManager 的职责划分
RenderEngine（引擎核心）

作为全局的调度者，负责：

初始化图形 API（OpenGL / Vulkan / DX12）

创建/销毁窗口和上下文

管理 RenderManager / SceneManager / ResourceManager

驱动整个渲染帧循环（update → render → present）

它不直接管具体的绘制细节，只是调用 RenderManager 去执行渲染。

RenderManager（渲染子系统管理器）

负责真正的绘制流程：

从 Scene 中获取对象（ModelObject、LightObject、Camera）

组织渲染队列（比如按材质/透明度/距离排序）

上传数据到 GPU（Mesh VBO、Texture、UBO 等）

调用底层 API（glDraw*/vkCmdDraw 等）

可细分职责：

渲染准备阶段：清理缓冲区、设置 viewport

遍历场景对象：收集需要绘制的模型和光源

执行绘制：绑定 shader/program → 设置 uniform → draw call

后处理：bloom、shadow、HDR、tone mapping 等

## 模块职责划分

- RenderEngine（引擎层）
- GPU Resource Manager
    - 保存所有 GPU 资源的句柄（Buffer、Texture、Shader）
    - 按需创建/销毁 GPU 资源
    - GPU资源和CPU资源采用相同ID管理（确保不会重复加载资源）
- Resource Manager(CPU 资源)
- Scene Manager
- Render Manager
- Input Manager
- Window Manager

- GPU API 抽象（RHI）
# 可优化
1. shader当前采用固定格式

可用方案：多套着色器，按需切换

为不同顶点格式的模型写不同的着色器。
比如：
Shader_PosTex 处理只有位置+UV 的模型。
Shader_PosNormal 处理位置+法线的模型。
Shader_Full 处理位置+法线+UV+切线的模型。
渲染时，根据模型的顶点格式选择对应的 Shader。
优点：更高效，显存占用少。
缺点：Shader 数量爆炸，管理起来麻烦。

一个shader对应多种顶点格式 通过条件判断决定是否使用某些属性。
例如：
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;   // 可选
layout (location = 2) in vec2 aTexCoord; // 可选

uniform bool useNormal;
uniform bool useTexcoord;

void main() {
    if (useNormal) { ... }
    if (useTexcoord) { ... }
}
加载模型时，如果模型没有某个属性 → 在 VAO 里给这个 attribute 禁用 (glDisableVertexAttribArray)。
优点：只需一套 Shader，灵活。
缺点：Shader 逻辑复杂，可能有分支开销。


1. 当前使用全局唯一ID管理资源

可以考虑对象池 + Handle (index + generation) 的方式管理资源

1. 当前模式为单线程

1. 当前渲染管线为Forward（不支持透明物体）

1. 当前未实现灯光管理

1. 当前DrawCall模式为逐个对象绘制，可以考虑用Indirect Drawing的基本思路
OpenGL 提供了一种方式：把绘制命令本身（例如 indexCount、instanceCount、baseIndex、baseVertex、baseInstance 等）放进 GPU Buffer（GL_DRAW_INDIRECT_BUFFER），
然后用一次 API 调用，让 GPU 批量执行这些命令。
也就是说：
以前：CPU 多次调用 glDrawElements，把参数从 CPU 传给 GPU。
现在：CPU 一次调用 glMultiDrawElementsIndirect，GPU 从 buffer 中自己读出所有 draw 参数。

1. 当前未实现后处理
1. 当前未实现实例化渲染
# 参考

[Angelo1211/HybridRenderingEngine: Clustered Forward/Deferred renderer with Physically Based Shading, Image Based Lighting and a whole lot of OpenGL.](https://github.com/Angelo1211/HybridRenderingEngine)

![](./assets/hybridRenderEngineStructure.svg)
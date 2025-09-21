# 介绍
基于OpenGL实现的渲染引擎

项目源码编码为windows默认编码GBK

# 待办

- [x] 结构调整
- [x] 绘制第一幅点云
- [ ] 修改相机控制
- [ ] 修改事件分发方案
- [ ] 改用SDL2管理窗口
- [ ] 场景加载
- [ ] 着色器
- [ ] 重新设计项目架构
- [ ] 模型加载
- [ ] 灯光添加
- [ ] 模型渲染
- [ ] 材质
- [ ] 纹理
- [ ] PBR材质
- [ ] 光追渲染管线
- [ ] imgui管理窗口
- [ ] 日志 spdlog模块

# 功能介绍

1. 滚轮放大缩小场景

2. 左键拖拽旋转场景

3. ctrl+左键拖拽平移场景

4. 空格键复位

# 项目结构

应用-》场景-》渲染-》窗口和OpenGL上下文

应用层（Application）→ 场景层（Scene）→ 渲染层（Renderer）→ 资源层（Resources）                

​                                              └——— 输入层（Input）—┘

# 仓库结构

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

# 参考

[Angelo1211/HybridRenderingEngine: Clustered Forward/Deferred renderer with Physically Based Shading, Image Based Lighting and a whole lot of OpenGL.](https://github.com/Angelo1211/HybridRenderingEngine)

![](./assets/hybridRenderEngineStructure.svg)
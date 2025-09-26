#include "RenderManager.h"
RenderManager::RenderManager(std::shared_ptr<SceneManager> sceneMgr, std::shared_ptr<Camera> camerat, std::shared_ptr<ResourceManager> rsMgr) :
    sceneManager(sceneMgr),camera(camerat),resourceManager(rsMgr) {
    shader=Shader(std::string(PROJECT_ROOT_DIR) + "/shaders/basic.vs", std::string(PROJECT_ROOT_DIR) + "/shaders/Blinn-Phong.fs");
}

void RenderManager::renderScene() {
    if (!currentScene) {
        std::cerr << "No scene to render!" << std::endl;
        return;
    }
    else {
        shader.Use();

        shader.setMat4("view", camera->getViewMatrix()); // 视图矩阵
        shader.setMat4("projection", camera->getPerspectiveMatrix()); // 视图矩阵
        // 遍历场景中的模型和光源，执行渲染逻辑
        for (const auto& modelObj : currentScene->getModels()) {
            // 获取模型数据并进行渲染
            // 这里假设有一个函数 renderModel 来处理具体的渲染
            // renderModel(modelObj);
            renderModel(*modelObj);
        }
        for (const auto& lightObj : currentScene->getLights()) {
            // 获取光源数据并进行处理
            // 这里假设有一个函数 processLight 来处理光源
            // processLight(lightObj);
		}
    }
}
void RenderManager::renderModel(ModelObject& modelObj) {

    //这里应该进一步封装，modelObj的绘制应该由Scene管理，Scene
	shader.setMat4("model", modelObj.getModelMatrix());
    glBindVertexArray(resourceManager->getMeshGL(modelObj.getId()).vao);
    /*
    * mode：绘制模式，指定图元类型。常用值：
        GL_POINTS：绘制点
        GL_LINES：绘制线段（每 2 个顶点一条线）
        GL_LINE_STRIP：绘制连续线段
        GL_TRIANGLES：绘制三角形（每 3 个顶点一个三角形）
        GL_TRIANGLE_STRIP：绘制连续三角形带
    */
    glDrawArrays(GL_POINTS, 0, modelObj.getVertexCount());

    
    // 绑定VAO并绘制模型
    // 假设模型有一个方法 bind() 来绑定其VAO
    // model->bind();
    // 绘制调用，假设模型有一个方法 draw() 来执行绘制
    // model->draw();
}
void RenderManager::renderScene(int id) {
    if(id!=currentSceneIndex) {
        if(!sceneManager->switchCurrentScene(id)) {
            std::cerr << "Failed to set current scene to ID: " << id << std::endl;
            return;
        }
        currentSceneIndex = id;
		currentScene = sceneManager->getCurrentScene();
	}
	renderScene();

}


void RenderManager::buildDrawCalls() {

}

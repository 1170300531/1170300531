#include <iostream>
#include <vector>

// 假设已经包含了 GLAD/GLFW 等库
// #include <glad/glad.h>
// #include <GLFW/glfw3.h>

/**
 * 这是一个简化的 OpenGL 渲染到纹理的完整流程示例代码。
 * 包含：FBO 设置、纹理附件、RBO 附件、屏幕四边形 VAO 以及渲染循环逻辑。
 */

// 屏幕四边形的顶点数据 (标准化设备坐标 NDC)
float quadVertices[] = { 
	// 位置          // 纹理坐标
	-1.0f,  1.0f,  0.0f, 1.0f,
	-1.0f, -1.0f,  0.0f, 0.0f,
	 1.0f, -1.0f,  1.0f, 0.0f,

	-1.0f,  1.0f,  0.0f, 1.0f,
	 1.0f, -1.0f,  1.0f, 0.0f,
	 1.0f,  1.0f,  1.0f, 1.0f
};

void SetupRenderToTexture(unsigned int& fbo, unsigned int& textureColorbuffer, unsigned int& rbo, unsigned int width, unsigned int height)
{
	// 1. 创建帧缓冲对象 (FBO)
	glGenFramebuffers(1, &fbo);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);

	// 2. 创建颜色附件纹理
	glGenTextures(1, &textureColorbuffer);
	glBindTexture(GL_TEXTURE_2D, textureColorbuffer);
	// 注意：最后一个参数为 NULL，因为我们只分配内存，不初始化数据
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	// 将纹理附加到当前绑定的帧缓冲对象
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureColorbuffer, 0);

	// 3. 创建渲染缓冲对象 (RBO) 用于深度和模板测试
	glGenRenderbuffers(1, &rbo);
	glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	// 使用 GL_DEPTH24_STENCIL8 格式
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);

	// 将渲染缓冲对象附加到帧缓冲的深度和模板附件上
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

	// 4. 检查帧缓冲是否完整
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cerr << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
	}

	// 解绑帧缓冲，回到默认帧缓冲
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void SetupScreenQuad(unsigned int& quadVAO, unsigned int& quadVBO)
{
	glGenVertexArrays(1, &quadVAO);
	glGenBuffers(1, &quadVBO);
	glBindVertexArray(quadVAO);
	glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
	
	// 位置属性
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	// 纹理坐标属性
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
}

// 渲染循环中的逻辑示例
/*
void RenderLoop()
{
	while (!glfwWindowShouldClose(window))
	{
		// ------ 第一阶段：渲染场景到自定义帧缓冲 (FBO) ------
		glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
		glEnable(GL_DEPTH_TEST); // 开启深度测试来渲染 3D 场景

		// 清除自定义帧缓冲
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// 绘制你的 3D 场景
		// drawScene();

		// ------ 第二阶段：将 FBO 的纹理渲染到默认帧缓冲 (屏幕) ------
		glBindFramebuffer(GL_FRAMEBUFFER, 0); // 返回默认帧缓冲
		glDisable(GL_DEPTH_TEST); // 绘制全屏四边形不需要深度测试

		// 清除默认帧缓冲
		glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// 使用专门用于屏幕绘制的简单着色器
		screenShader.use();
		glBindVertexArray(quadVAO);
		glBindTexture(GL_TEXTURE_2D, textureColorbuffer); // 使用第一阶段生成的纹理
		glDrawArrays(GL_TRIANGLES, 0, 6);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}
*/

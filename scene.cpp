#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <cmath>
#include <iostream>

#define M_PI 3.14159265358979323846

static const char* vertexShaderSrc = R"glsl(
#version 330 core
in vec2 vPosition;
in vec4 vColor;
out vec4 fColor;
void main() {
    gl_Position = vec4(vPosition, 0.0, 1.0);
    fColor = vColor;
}
)glsl";

static const char* fragmentShaderSrc = R"glsl(
#version 330 core
in vec4 fColor;
out vec4 fragColor;
void main() {
    fragColor = fColor;
}
)glsl";

GLuint compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint len;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len);
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        std::cerr << "Shader compile error:\n" << log.data() << std::endl;
        exit(1);
    }
    return shader;
}

GLuint createProgram() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSrc);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);

    glBindAttribLocation(prog, 0, "vPosition");
    glBindAttribLocation(prog, 1, "vColor");

    glLinkProgram(prog);

    GLint success;
    glGetProgramiv(prog, GL_LINK_STATUS, &success);
    if (!success) {
        GLint len;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len);
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        std::cerr << "Program link error:\n" << log.data() << std::endl;
        exit(1);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

void buildCircleFan(std::vector<float>& pos2d, std::vector<float>& colors,
    float cx, float cy, float r, int segments,
    float innerR, float innerG, float innerB,
    float outerR, float outerG, float outerB)
{
    pos2d.push_back(cx);
    pos2d.push_back(cy);
    colors.insert(colors.end(), { innerR, innerG, innerB, 1.0f });

    for (int i = 0; i <= segments; ++i) {
        float ang = (float)i / segments * 2.0f * (float)M_PI;
        float x = cx + cosf(ang) * r;
        float y = cy + sinf(ang) * r;

        pos2d.push_back(x);
        pos2d.push_back(y);

        colors.insert(colors.end(), { outerR, outerG, outerB, 1.0f });
    }
}

void buildBackground(std::vector<float>& pos2d, std::vector<float>& colors) {
    pos2d = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
        -1.0f,  1.0f,
         1.0f,  1.0f
    };

    colors = {
        1.0f, 0.6f, 0.2f, 1.0f,
        1.0f, 0.6f, 0.2f, 1.0f,
        0.0f, 0.0f, 0.5f, 1.0f,
        0.0f, 0.0f, 0.5f, 1.0f
    };
}

void buildMountain(std::vector<float>& pos2d, std::vector<float>& colors,
    float baseY, float peakHeight, float startX, float endX)
{
    float width = endX - startX;
    float step = width / 8.0f;

    for (int i = 0; i < 8; ++i) {
        float x1 = startX + i * step;
        float x2 = startX + (i + 1) * step;

        float y1 = baseY + ((i % 2 == 0) ? peakHeight : peakHeight * 0.6f);
        float y2 = baseY + (((i + 1) % 2 == 0) ? peakHeight : peakHeight * 0.6f);

        pos2d.insert(pos2d.end(), { x1, baseY, x2, baseY, x1, y1 });
        colors.insert(colors.end(), {
            0.2f, 0.0f, 0.2f, 1.0f,
            0.2f, 0.0f, 0.2f, 1.0f,
            0.6f, 0.4f, 0.8f, 1.0f
            });

        pos2d.insert(pos2d.end(), { x2, baseY, x2, y2, x1, y1 });
        colors.insert(colors.end(), {
            0.2f, 0.0f, 0.2f, 1.0f,
            0.6f, 0.4f, 0.8f, 1.0f,
            0.6f, 0.4f, 0.8f, 1.0f
            });
    }
}

void buildEllipse(std::vector<float>& pos2d, std::vector<float>& colors,
    float cx, float cy, float rx, float ry, int segments,
    float r, float g, float b)
{
    pos2d.push_back(cx);
    pos2d.push_back(cy);
    colors.insert(colors.end(), { r, g, b, 1.0f });

    for (int i = 0; i <= segments; ++i) {
        float ang = (float)i / segments * 2.0f * (float)M_PI;
        pos2d.push_back(cx + cosf(ang) * rx);
        pos2d.push_back(cy + sinf(ang) * ry);
        colors.insert(colors.end(), { r, g, b, 1.0f });
    }
}

GLuint createVAO(const std::vector<float>& positions, const std::vector<float>& colors) {
    GLuint vao, vboPos, vboCol;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vboPos);
    glBindBuffer(GL_ARRAY_BUFFER, vboPos);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(float), positions.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &vboCol);
    glBindBuffer(GL_ARRAY_BUFFER, vboCol);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(float), colors.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    return vao;
}

int main() {
    if (!glfwInit()) {
        std::cerr << "GLFW Initialization Failed!\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(500, 500, "Sunset Landscape", nullptr, nullptr);
    if (!window) {
        std::cerr << "Window creation failed!\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD Initialization Failed!\n";
        return -1;
    }

    GLuint program = createProgram();
    glUseProgram(program);

    // Background
    std::vector<float> bgPos, bgCol;
    buildBackground(bgPos, bgCol);
    GLuint bgVAO = createVAO(bgPos, bgCol);

    // Sun
    std::vector<float> sunPos, sunCol;
    buildCircleFan(sunPos, sunCol, 0.0f, 0.6f, 0.25f, 100,
        1.0f, 1.0f, 0.3f,
        1.0f, 0.5f, 0.0f);
    GLuint sunVAO = createVAO(sunPos, sunCol);
    GLsizei sunVerts = sunPos.size() / 2;

    // Mountains
    std::vector<float> mountain1Pos, mountain1Col;
    buildMountain(mountain1Pos, mountain1Col, -0.3f, 0.5f, -1.0f, 1.0f);
    GLuint mountainVAO = createVAO(mountain1Pos, mountain1Col);
    GLsizei mountainVerts = mountain1Pos.size() / 2;

    // Lake
    std::vector<float> lakePos, lakeCol;
    buildEllipse(lakePos, lakeCol, 0.0f, -0.7f, 0.6f, 0.15f, 60, 0.0f, 0.3f, 0.8f);
    GLuint lakeVAO = createVAO(lakePos, lakeCol);
    GLsizei lakeVerts = lakePos.size() / 2;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw background
        glBindVertexArray(bgVAO);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        // Draw sun
        glBindVertexArray(sunVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, sunVerts);

        // Draw mountains
        glBindVertexArray(mountainVAO);
        glDrawArrays(GL_TRIANGLES, 0, mountainVerts);

        // Draw lake
        glBindVertexArray(lakeVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, lakeVerts);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}

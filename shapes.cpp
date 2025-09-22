#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <cmath>
#include <iostream>

#define M_PI 3.14159265358979323846

static const char* vertexShaderSrc = R"glsl(
#version 330 core
in vec2 vPosition;    // Position of vertex
in vec4 vColor;       // Color of vertex
out vec4 fColor;      // Pass to fragment shader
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
    float yScale = 1.0f, bool gradient = true)
{
    pos2d.push_back(cx);
    pos2d.push_back(cy);

    if (!gradient) colors.insert(colors.end(), { 1.0f, 0.0f, 0.0f, 1.0f });
    else colors.insert(colors.end(), { 0.1f, 0.0f, 0.0f, 1.0f });

    for (int i = 0; i <= segments; ++i) {
        float ang = (float)i / segments * 2.0f * (float)M_PI;
        float x = cx + cosf(ang) * r;
        float y = cy + sinf(ang) * r * yScale;

        pos2d.push_back(x);
        pos2d.push_back(y);

        if (!gradient) {
            colors.insert(colors.end(), { 1.0f, 0.0f, 0.0f, 1.0f });
        }
        else {
            float red = 0.5f - 0.5f * cosf(ang);
            colors.insert(colors.end(), { red, 0.0f, 0.0f, 1.0f });
        }
    }
}

void buildSquareStrip(std::vector<float>& pos2d, std::vector<float>& colors,
    float cx, float cy, float halfSize,
    float r, float g, float b)
{
    pos2d.insert(pos2d.end(), {
        cx - halfSize, cy - halfSize,
        cx + halfSize, cy - halfSize,
        cx - halfSize, cy + halfSize,
        cx + halfSize, cy + halfSize
        });
    for (int i = 0; i < 4; ++i) {
        colors.insert(colors.end(), { r, g, b, 1.0f });
    }
}

void buildTriangle(std::vector<float>& pos2d, std::vector<float>& colors,
    float cx, float cy, float size)
{
    float angles[3] = { M_PI / 2.0f, M_PI / 2.0f + 2.094f, M_PI / 2.0f + 4.188f };
    float vertexColors[9] = {
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    };

    for (int i = 0; i < 3; ++i) {
        float ang = angles[i];
        float x = cx + cosf(ang) * size;
        float y = cy + sinf(ang) * size;
        pos2d.push_back(x);
        pos2d.push_back(y);

        colors.insert(colors.end(), { vertexColors[i * 3], vertexColors[i * 3 + 1], vertexColors[i * 3 + 2], 1.0f });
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

    GLFWwindow* window = glfwCreateWindow(500, 500, "OpenGL Shapes", nullptr, nullptr);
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

    // Ellipse
    std::vector<float> ellipsePos, ellipseCol;
    buildCircleFan(ellipsePos, ellipseCol, -0.65f, 0.7f, 0.18f, 80, 0.5f, false);
    GLuint ellipseVAO = createVAO(ellipsePos, ellipseCol);
    GLsizei ellipseVerts = ellipsePos.size() / 2;

    // Circle
    std::vector<float> circlePos, circleCol;
    buildCircleFan(circlePos, circleCol, 0.65f, 0.7f, 0.18f, 100, 1.0f, true);
    GLuint circleVAO = createVAO(circlePos, circleCol);
    GLsizei circleVerts = circlePos.size() / 2;

    // Triangle
    std::vector<float> triPos, triCol;
    buildTriangle(triPos, triCol, 0.0f, 0.7f, 0.22f);
    GLuint triVAO = createVAO(triPos, triCol);

    //Squares
    struct Square { GLuint vao; GLsizei count; };
    std::vector<Square> squares;
    std::vector<float> squareSizes = { 0.80f, 0.64f, 0.48f, 0.32f, 0.20f, 0.10f };

    for (size_t i = 0; i < squareSizes.size(); ++i) {
        float s = squareSizes[i] / 2.0f;
        bool isWhite = (i % 2 == 0);

        std::vector<float> sqPos, sqCol;
        if (isWhite) buildSquareStrip(sqPos, sqCol, 0.0f, -0.15f, s, 1.0f, 1.0f, 1.0f);
        else buildSquareStrip(sqPos, sqCol, 0.0f, -0.15f, s, 0.0f, 0.0f, 0.0f);

        GLuint vao = createVAO(sqPos, sqCol);
        squares.push_back({ vao, (GLsizei)(sqPos.size() / 2) });
    }

    std::vector<float> centerSqPos, centerSqCol;
    buildSquareStrip(centerSqPos, centerSqCol, 0.0f, -0.15f, 0.05f, 0.0f, 0.0f, 0.0f);
    GLuint centerSqVAO = createVAO(centerSqPos, centerSqCol);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw ellipse
        glBindVertexArray(ellipseVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, ellipseVerts);

        // Draw triangle
        glBindVertexArray(triVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Draw circle
        glBindVertexArray(circleVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, circleVerts);

        // Draw squares
        for (auto& sq : squares) {
            glBindVertexArray(sq.vao);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, sq.count);
        }

        // Draw center square
        glBindVertexArray(centerSqVAO);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}

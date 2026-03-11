#include "../vmlib/mat44.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <vector>
#include <cstddef>

#include "../third_party/fontstash/include/fontstash.h"

// define structs
struct TextVertex {
    float x, y;
    float u, v;
    unsigned char r, g, b, a;
};

struct textRenderer {
    GLuint text;
    int width, height;
    GLuint vao;
    GLuint vbo;
    GLuint shaderProgram;
    float screenWidth, screenHeight;

    void initialise(){
        glGenTextures(1, &text);
        glBindTexture(GL_TEXTURE_2D, text);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);

        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);

        GLsizei stride = sizeof(TextVertex);

        // position
        glVertexAttribPointer(
            0,
            2,
            GL_FLOAT,
            GL_FALSE,
            stride,
            (void*)offsetof(TextVertex, x)
        );

        // textrue co-ords
        glVertexAttribPointer(
            1,
            2,
            GL_FLOAT,
            GL_FALSE,
            stride,
            (void*)offsetof(TextVertex, u)
        );

        // colour
        glVertexAttribPointer(
            2,
            4,
            GL_UNSIGNED_BYTE,
            GL_TRUE,
            stride,
            (void*)offsetof(TextVertex, r)
        );


        glEnableVertexAttribArray(0); // position
        glEnableVertexAttribArray(1); // texcoord
        glEnableVertexAttribArray(2); // color

        glBindVertexArray(0);
    }

};

// function declarations
int createText(void* userPtr, int width, int height);
void drawText(void* userPtr, const float* verts, const float* tcoords, const unsigned int* colors, int nverts);
void updateText(void* userPtr, int* rect, const unsigned char* data);
void deleteText(void* userPtr);
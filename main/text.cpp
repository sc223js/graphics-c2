#include "text.hpp"
#include <vector>

int createText(void* userPtr, int width, int height){

    textRenderer* renderer = (textRenderer*)userPtr;

    renderer->width = width;
    renderer->height = height;

    // texture allocation
    glBindTexture(GL_TEXTURE_2D, renderer->text);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);

    return 1;
}

void drawText(void* userPtr, const float* verts, const float* tcoords, const unsigned int* colors, int nverts){
    textRenderer* renderer = (textRenderer*)userPtr;

    if (nverts == 0) return;

    // update textvert
    std::vector<TextVertex> vertices;
    vertices.reserve(nverts);

    for (int i = 0; i < nverts; i++) {
        TextVertex vtx;
        vtx.x = verts[i * 2 + 0];
        vtx.y = verts[i * 2 + 1];
        vtx.u = tcoords[i * 2 + 0];
        vtx.v = tcoords[i * 2 + 1];

        unsigned int color = colors[i];
        vtx.r = (color >> 0) & 0xFF;
        vtx.g = (color >> 8) & 0xFF;
        vtx.b = (color >> 16) & 0xFF;
        vtx.a = (color >> 24) & 0xFF;

        vertices.push_back(vtx);
    }

    // bind shader program
    glUseProgram(renderer->shaderProgram);


    Mat44f projection = make_orthographic_projection(
        0.0f, renderer->screenWidth,
        renderer->screenHeight, 0.0f,
        -1.0f, 1.0f
    );

    GLint projLoc = glGetUniformLocation(renderer->shaderProgram, "projection");
    glUniformMatrix4fv(projLoc, 1, GL_TRUE, projection.v);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, renderer->text);
    GLint texLoc = glGetUniformLocation(renderer->shaderProgram, "text");
    glUniform1i(texLoc, 0);  // texture sampler unit 0

    glBindVertexArray(renderer->vao);
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(TextVertex), vertices.data(), GL_DYNAMIC_DRAW);

    glDrawArrays(GL_TRIANGLES, 0, nverts);

    glBindVertexArray(0);
}

void updateText(void* userPtr, int* rect, const unsigned char* data) {
    textRenderer* renderer = (textRenderer*)userPtr;

    if (!data) return;

    glBindTexture(GL_TEXTURE_2D, renderer->text);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // upload atlas
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
        renderer->width, renderer->height,
        GL_RED, GL_UNSIGNED_BYTE, data);
}

void deleteText(void* userPtr){
    textRenderer* renderer = (textRenderer*)userPtr;
    glDeleteTextures(1, &renderer->text);
    glDeleteBuffers(1, &renderer->vbo);
    glDeleteVertexArrays(1, &renderer->vao);
    free(renderer);
}

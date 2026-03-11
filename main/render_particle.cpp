#include "render_particle.hpp"
#include <glad/glad.h>
#include "state.hpp"

GLuint create_particle_vao(ParticleSystem& particleSystem)
{
    GLuint vao = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &particleSystem.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, particleSystem.vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        ParticleSystem::MAX_PARTICLES * 3 * sizeof(float),
        &particleSystem.particles,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        0,
        nullptr
    );
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    return vao;
}

void render_particles(
    const State_& state,
    const Mat44f& world2camera,
    const Mat44f& projection,
    GLuint texture,
    GLuint vao
) {
    auto& sys = state.particleSystem;

    float data[ParticleSystem::MAX_PARTICLES * 3];
    size_t count = 0;

    for (auto& p : sys.particles) {
        if (!p.active) continue;
        data[count * 3 + 0] = p.positions.x;
        data[count * 3 + 1] = p.positions.y;
        data[count * 3 + 2] = p.positions.z;
        count++;
    }

    if (count == 0) return;

    glBindBuffer(GL_ARRAY_BUFFER, sys.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, count * 3 * sizeof(float), data);

    glUseProgram(state.particleProg->programId());

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture);

    Mat44f m = kIdentity44f;
    Mat44f mvp = projection * world2camera * m;

    glUniformMatrix4fv(0, 1, GL_TRUE, mvp.v);
    glUniform1f(1, 100.0f);

    glBindVertexArray(vao);
    glDrawArrays(GL_POINTS, 0, count);
}
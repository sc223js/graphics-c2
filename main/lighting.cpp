#include "lighting.hpp"

void upload_lighting(const ShaderProgram& prog,
    const State_& state,
    const Vec3f& cameraPos,
    Vec3f pointLight1Pos, Vec3f pointLight2Pos, Vec3f pointLight3Pos
)
{
    glUseProgram(prog.programId());

    Vec3f dir = normalize(Vec3f(0.f, 1.f, -1.f));

    glUniform3fv(3, 1, &dir.x);
    glUniform3f(4, 1.f, 1.f, 1.f);
    glUniform3f(5, 0.05f, 0.05f, 0.05f);

    glUniform3fv(6, 1, &cameraPos.x);
    glUniform1f(7, state.lighting.directLight);

    glUniform3fv(8, 1, &pointLight1Pos.x);
    glUniform3fv(9, 1, &state.lighting.pointLight1Color.x);
    glUniform1f(10, state.lighting.pointLight1);

    glUniform3fv(11, 1, &pointLight2Pos.x);
    glUniform3fv(12, 1, &state.lighting.pointLight2Color.x);
    glUniform1f(13, state.lighting.pointLight2);

    glUniform3fv(14, 1, &pointLight3Pos.x);
    glUniform3fv(15, 1, &state.lighting.pointLight3Color.x);
    glUniform1f(16, state.lighting.pointLight3);
}


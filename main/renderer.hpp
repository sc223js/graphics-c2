#pragma once
#include "state.hpp"
#include "../vmlib/mat44.hpp"
#include <glad/glad.h>
#include "state.hpp"
#include "lighting.hpp"
#include "../vmlib/mat33.hpp"
#include "state.hpp"
#include "camera.hpp"
#include "render_particle.hpp"


struct SceneAssets {
    GLuint landscapeVAO;
    GLuint landingPadVAO;
    GLuint spaceshipVAO;

    GLuint landscapeTex;

    std::size_t landscapeCount;
    std::size_t padCount;
    std::size_t spaceshipCount;
};

void draw_scene(
    const State_& state,
    const Mat44f& world2camera,
    const Mat44f& projection,
    const Vec3f& cameraPos,
    const SceneAssets& assets
);

void render_view(
    State_& state,
    int viewportX, int viewportY, int viewportWidth, int viewportHeight,
    int cameraMode,
    GLuint particleTexture,
    GLuint particleVao,
    SceneAssets const& assets
);
#pragma once
#include <glad/glad.h>
#include "state.hpp"


void upload_lighting(
    const ShaderProgram& prog,
    const State_& state,
    const Vec3f& cameraPos,
    Vec3f pointLight1Pos, 
    Vec3f pointLight2Pos, 
    Vec3f pointLight3Pos
);

#pragma once
#include "../vmlib/mat44.hpp"
#include "particle.hpp"
#include "state.hpp"

GLuint create_particle_vao(ParticleSystem& particleSystem);

void render_particles(
    const State_& state,
    const Mat44f& world2camera,
    const Mat44f& projection,
    GLuint texture,
    GLuint vao
);

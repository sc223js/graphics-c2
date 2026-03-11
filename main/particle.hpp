#pragma once
#include "../vmlib/vec3.hpp"
#include <glad/glad.h>

struct Particle {
    Vec3f positions;
    Vec3f velocity;
    float lifetime;
    float maxLifetime;
    bool active;
};

struct ParticleSystem {
    static constexpr std::size_t MAX_PARTICLES = 1000;

    Particle particles[MAX_PARTICLES];
    float emissionRate = 100.f;
    float emissionAccumulator = 0.f;

    std::size_t lastUsedParticle = 0;

    GLuint vbo;
};

void init_particle_system(ParticleSystem& particleSystem);
void update_particles(ParticleSystem& particleSystem, float dt, Vec3f const& pos, Vec3f const& direction);
void create_particle(Particle& particle, Vec3f const& pos, Vec3f const& direction);
std::size_t find_unused_particle(ParticleSystem&);
void reset_particles(ParticleSystem& particleSystem);
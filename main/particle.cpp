#include "particle.hpp"
#include <random>
#include "../vmlib/vec3.hpp"

std::mt19937 rng(42);
std::uniform_real_distribution<float> dist(0.f, 1.f);

float randomFloat(float min, float max)
{
    return min + (max - min) * dist(rng);
}

void update_particles(
    ParticleSystem& particleSystem,
    float deltaTime,
	Vec3f const& emitPosition,
	Vec3f const& emitDirection
)
{
    particleSystem.emissionAccumulator += particleSystem.emissionRate * deltaTime;

    // Spawn whole particles
    while (particleSystem.emissionAccumulator >= 1.f)
    {
        std::size_t idx = find_unused_particle(particleSystem);
        create_particle(particleSystem.particles[idx], emitPosition, emitDirection);
        particleSystem.emissionAccumulator -= 1.f;
    }
    for (std::size_t i = 0; i < ParticleSystem::MAX_PARTICLES; ++i)
    {
        Particle& particle = particleSystem.particles[i];

        if (!particle.active)
            continue;

        particle.lifetime += deltaTime;

        // reset particle
        if (particle.lifetime >= particle.maxLifetime)
        {
			particle.positions = Vec3f(0.f);
			particle.velocity = Vec3f(0.f);
            particle.active = false;
            continue;
        }

        particle.positions += particle.velocity * deltaTime;
    }
}

void init_particle_system(ParticleSystem& particleSystem) {
    for (std::size_t i = 0; i < ParticleSystem::MAX_PARTICLES; ++i)
    {
        particleSystem.particles[i].active = false;
    }
}

std::size_t find_unused_particle(ParticleSystem& particleSystem)
{
    for (std::size_t i = particleSystem.lastUsedParticle; i < ParticleSystem::MAX_PARTICLES; ++i)
    {
        if (!particleSystem.particles[i].active)
        {
            particleSystem.lastUsedParticle = i;
            return i;
        }
    }

    for (std::size_t i = 0; i < particleSystem.lastUsedParticle; ++i)
    {
        if (!particleSystem.particles[i].active)
        {
            particleSystem.lastUsedParticle = i;
            return i;
        }
    }

    particleSystem.lastUsedParticle = 0;
    return 0;
}

void create_particle(Particle& particle, Vec3f const& position, Vec3f const& direction)
{
    particle.positions = position + Vec3f{
        randomFloat(-0.3f, 0.3f),
        randomFloat(-0.3f, 0.3f),
        randomFloat(-0.3f, 0.3f)
    };

    float speed = randomFloat(8.f, 15.f);
    // introduce slight offset randomness to the particles 
    Vec3f spread{
        randomFloat(-0.1f, 0.1f),
        randomFloat(-0.1f, 0.1f),
        randomFloat(-0.1f, 0.1f)
    };

    // normalised as we are only interested in the direction here
    // and ensure magnitude doesnt affect speed calculation
    particle.velocity = normalize(direction + spread) * speed;

    particle.lifetime = 0.f;
    // random lifetime
    particle.maxLifetime = randomFloat(0.5f, 1.2f);
    particle.active = true;
}

void reset_particles(ParticleSystem& particleSystem)
{
    // Deactivate all particles
    for (std::size_t i = 0; i < ParticleSystem::MAX_PARTICLES; ++i)
    {
        particleSystem.particles[i].active = false;
    }

    // Reset emission state
    particleSystem.lastUsedParticle = 0;
    particleSystem.emissionAccumulator = 0.f;
}
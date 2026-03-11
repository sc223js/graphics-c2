#include "spaceship.hpp"

#include <numbers>
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"

#include "cone.hpp"
#include "rectangle.hpp"
#include "cylinder.hpp"
#include "cone_frustum.hpp"


SimpleMeshData make_spaceship() {
	SimpleMeshData spaceship;

	// Define base positions and sizes
	float coneHeight = 0.9f;
	float coneStart = 0.f;                            // Exhaust cone at base
	float coneEnd = coneStart + coneHeight;           // Where exhaust cone ends
	float frustumStart = coneEnd;                     // Frustum starts at end of exhaust cone
	float frustumHeight = 4.f;
	float frustumEnd = frustumStart + frustumHeight;  // Where frustum ends

	// Bottom cone (exhaust) - at base
	auto coneMesh = make_cone(
		false,
		32,
		Vec3f{ 1.f, 0.f, 0.f },
		make_translation({ 0.f, coneStart, 0.f }) *
		make_scaling(0.7f, coneHeight, 0.7f) *
		make_rotation_z(std::numbers::pi_v<float> / 2.f)
	);

	// Main body (frustum) - starts where exhaust cone ends
	auto frustumMesh = make_cone_frustum(
		true, 32, 1.2f, 0.8f,
		Vec3f{ 1.f, 1.f, 1.f },
		make_translation({ 0.f, frustumStart, 0.f }) *
		make_scaling(1.f, frustumHeight, 1.f) *
		make_rotation_z(std::numbers::pi_v<float> / 2.f)
	);

	// Nose cone - on top of frustum
	auto coneHeadMesh = make_cone(
		true,
		32,
		Vec3f{ 1.f, 0.f, 0.f },
		make_translation({ 0.f, frustumEnd, 0.f }) *
		make_scaling(0.8f, 0.8f, 0.8f) *
		make_rotation_z(std::numbers::pi_v<float> / 2.f)
	);


	auto mouthMesh = make_cylinder(
		true,
		16,
		Vec3f{ 0.f, 0.f, 1.f },
		make_translation({ 0.9f, 3.6f, 0.f }) *
		make_scaling(0.2f, 0.4f, 0.4f)
	);

	auto mouthMesh2 = make_cylinder(
		true,
		16,
		Vec3f{ 0.f, 0.f, 1.f },
		make_translation({ -1.1f, 3.6f, 0.f }) *
		make_scaling(0.2f, 0.4f, 0.4f)
	);

	auto finFront = make_rectangle(
		Vec3f{ 1.f, 0.f, 0.f },
		make_translation({ 0.f, 3.f, 1.1f }) *
		make_rotation_x(-std::numbers::pi_v<float> / 12.f) *
		make_translation({ -0.f, -1.f, -0.25f }) *
		make_scaling(0.1f, 2.f, 0.5f)
	);

	auto finBack = make_rectangle(
		Vec3f{ 1.f, 0.f, 0.f },
		make_translation({ 0.f, 3.f, -1.1f }) *
		make_rotation_x(std::numbers::pi_v<float> / 12.f) *
		make_translation({ -0.f, -1.f, -0.25f }) * 
		make_scaling(0.1f, 2.f, 0.5f)
	);

	auto leg1 = make_rectangle(
		Vec3f{ 0.5f, 0.5f, 0.5f },
		make_translation({ -0.075f, -0.f, 1.2f }) *
		make_scaling(0.15f, 2.f, 0.15f)
	);

	auto leg2 = make_rectangle(
		Vec3f{ 0.5f, 0.5f, 0.5f },
		make_translation({ -0.075f, -0.f, -1.35f }) *
		make_scaling(0.15f, 2.f, 0.15f)
	);

	auto leg3 = make_rectangle(
		Vec3f{ 0.5f, 0.5f, 0.5f },
		make_translation({ 1.2f, -0.f, -0.075f }) *
		make_scaling(0.15f, 2.f, 0.15f)
	);

	auto leg4 = make_rectangle(
		Vec3f{ 0.5f, 0.5f, 0.5f },
		make_translation({ -1.35f, -0.f, -0.075f }) *
		make_scaling(0.15f, 2.f, 0.15f)
	);


	spaceship = concatenate(spaceship, coneMesh);
	spaceship = concatenate(spaceship, frustumMesh);
	spaceship = concatenate(spaceship, mouthMesh);
	spaceship = concatenate(spaceship, mouthMesh2);
	spaceship = concatenate(spaceship, coneHeadMesh);
	spaceship = concatenate(spaceship, finFront);
	spaceship = concatenate(spaceship, finBack);
	spaceship = concatenate(spaceship, leg1);
	spaceship = concatenate(spaceship, leg2);
	spaceship = concatenate(spaceship, leg3);
	spaceship = concatenate(spaceship, leg4);

	return spaceship;


}
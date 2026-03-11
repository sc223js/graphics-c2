#include "animate.hpp"

Vec3f compute_bezier_curve(Vec3f p0, Vec3f p1, Vec3f p2, Vec3f p3, float t) {
	float u = 1.f - t;
	float t2 = t * t;
	float u2 = u * u;
	float t3 = t2 * t;
	float u3 = u2 * u;

	// Using the bezier formula
	Vec3f point = u3 * p0 +
		3.f * u2 * t * p1 +
		3.f * u * t2 * p2 +
		t3 * p3;
	return point;
}

Vec3f compute_bezier_tangent(Vec3f p0, Vec3f p1, Vec3f p2, Vec3f p3, float t) {
	float u = 1.f - t;
	float t2 = t * t;
	float u2 = u * u;

	Vec3f tangent =
		-3.f * u2 * (p0 - p1) +
		6.f * u * t * (p2 - p1) +
		3.f * t2 * (p3 - p2);

	return tangent;
}
#pragma once
#include "../vmlib/vec3.hpp"
#include "../vmlib/mat44.hpp"
#include "state.hpp"

struct CameraVectors
{
	Vec3f right;
	Vec3f up;
	Vec3f forward;
};

struct CameraResults
{
	CameraVectors camVectors;
	Vec3f cameraPosition;
};

CameraVectors compute_camera_vectors(Vec3f const& position, Vec3f const& target);
Mat44f compute_view_matrix(CameraVectors const& camVectors, Vec3f const& position);
CameraResults get_camera_vectors_for_mode(const State_& state, int cameraMode);
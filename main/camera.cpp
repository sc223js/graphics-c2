#include "camera.hpp"

// direction vectors for camera
CameraVectors compute_camera_vectors(Vec3f const& position, Vec3f const& target)
{
	CameraVectors vectors;

	Vec3f worldUp(0.f, 1.f, 0.f);
	vectors.forward = normalize(target - position);
	vectors.right = normalize(cross(vectors.forward, worldUp));
	vectors.up = cross(vectors.right, vectors.forward);
	return vectors;

}

// look at matrix
Mat44f compute_view_matrix(CameraVectors const& camVectors, Vec3f const& position)
{
	Vec3f t = -position;

	Mat44f camera = {
		{
			camVectors.right.x, camVectors.right.y, camVectors.right.z, dot(camVectors.right, t),
			camVectors.up.x,    camVectors.up.y,    camVectors.up.z,    dot(camVectors.up, t),
			-camVectors.forward.x, -camVectors.forward.y, -camVectors.forward.z, -dot(camVectors.forward, t),
			0.f,                0.f,                0.f,                1.f
		}
	};

	return camera;
}

// get the direction vectors and position for the specified camera mode
CameraResults get_camera_vectors_for_mode(const State_& state, int cameraMode) {
	Vec3f currentCameraPos = state.camera.cameraPosition;
	Vec3f target = currentCameraPos + Vec3f{
		std::cosf(state.camera.theta) * std::sinf(state.camera.phi),
		std::sinf(state.camera.theta),
		std::cosf(state.camera.theta) * std::cosf(state.camera.phi)
	};
	CameraVectors camVectors = compute_camera_vectors(
		currentCameraPos,
		target
	);

	if (cameraMode == 0) {
		return { camVectors, currentCameraPos };
	}
	else if (cameraMode == 1) {
		currentCameraPos =
			state.animation.currentShipPos - camVectors.forward * 20.f + Vec3f(0.f, 8.f, 0.f);
		camVectors = compute_camera_vectors(
			currentCameraPos,
			state.animation.currentShipPos
		);
		return { camVectors, currentCameraPos };
	}
	else if (cameraMode == 2) {
		Vec3f currentCameraPos = Vec3f(-50, 2, -55);
		camVectors = compute_camera_vectors(
			currentCameraPos,
			state.animation.currentShipPos
		);
		return { camVectors, currentCameraPos };
	}

	// fallback
	camVectors = compute_camera_vectors(
		state.animation.currentShipPos,
		state.animation.currentShipPos + Vec3f(0, 0, 1.f)
	);
	return { camVectors, currentCameraPos };
}
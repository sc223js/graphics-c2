#pragma once
#include "../support/program.hpp"
#include <numbers>
#include "particle.hpp"

struct LightingState {
	bool directLight = true;
	bool pointLight1 = true;
	bool pointLight2 = true;
	bool pointLight3 = true;
	Vec3f pointLight1Color = { 30.f, 0.f, 0.f };
	Vec3f pointLight2Color = { 0.f, 30.f, 0.f };
	Vec3f pointLight3Color = { 30.f, 0.f, 30.f };
};

struct AnimationState {
	bool started = false;
	bool paused = true;
	float time = 0.f;
	Vec3f currentShipPos = { -60.f, -1.f, -65.f };
	Vec3f spaceshipStartPos = { -60.f, -1.f, -65.f };
	float spaceshipYaw = 0.f;
	float spaceshipPitch = std::numbers::pi_v<float> / 2.f;
};

struct CameraState {
	bool cameraActive;
	bool actionZoomIn, actionZoomOut;

	bool moveForward, moveBackward;
	bool moveLeft, moveRight;
	bool moveUp, moveDown;

	Vec3f cameraPosition = { 0.f, 5.f, 10.f };;
	float phi, theta;
	float lastX, lastY;

	float quickMove;
	float slowMove;

	float baseSpeed = 1.0f;
	float fastMult = 5.0f;
	float slowMult = 0.7f;
};


struct State_
{
	ShaderProgram* textureProg;
	ShaderProgram* nonTextureProg;
	ShaderProgram* particleProg;

	CameraState camera;
	LightingState lighting;
	AnimationState animation;

	int cameraMode = 0;

	bool splitScreen = false;
	int leftCameraMode = 0;
	int rightCameraMode = 0;

	ParticleSystem particleSystem;
};
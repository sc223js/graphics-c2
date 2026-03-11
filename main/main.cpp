#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <print>
#include <numbers>
#include <typeinfo>
#include <stdexcept>

#include "../support/error.hpp"
#include "../support/program.hpp"
#include "../support/checkpoint.hpp"
#include "../support/debug_output.hpp"

#include "../vmlib/vec4.hpp"
#include "../vmlib/mat44.hpp"

#include "state.hpp"
#include "cone.hpp"
#include "defaults.hpp"
#include "loadobj.hpp"
#include "spaceship.hpp"
#include "particle.hpp"
#include <string>
#include "render_particle.hpp"
#include "renderer.hpp"
#include "ui.hpp"
#include "animate.hpp"
#include "camera.hpp"

namespace
{
	constexpr char const* kWindowTitle = "COMP3811 - CW2";
	
	constexpr float kMovementPerSecond_ = 5.f; // units per second
	constexpr float kMouseSensitivity_ = 0.01f; // radians per pixel

	// bezier curve paths 
	Vec3f pathP0 = { -60.f, -1.f, -65.f };
	Vec3f pathP1 = { -60.f,  80.f, -120.f };
	Vec3f pathP2 = { -20.f, 160.f,  100.f };
	Vec3f pathP3 = { 80.f, 220.f,  180.f };

	Vec4f localExhaustPos = Vec4f{ 0.f, 3.f, 0.f, 1.f };

	void glfw_callback_error_(int, char const*);
	void glfw_callback_key_(GLFWwindow*, int, int, int, int);
	void glfw_callback_motion_(GLFWwindow*, double, double);
	void glfw_callback_mouse_button_(GLFWwindow*, int, int, int);

	struct GLFWCleanupHelper
	{
		~GLFWCleanupHelper();
	};
	struct GLFWWindowDeleter
	{
		~GLFWWindowDeleter();
		GLFWwindow* window;
	};

}

int main() try
{
	// Initialize GLFW
	if( GLFW_TRUE != glfwInit() )
	{
		char const* msg = nullptr;
		int ecode = glfwGetError(&msg);
		throw Error( "glfwInit() failed with '{}' ({})", msg, ecode );
	}

	// Ensure that we call glfwTerminate() at the end of the program.
	GLFWCleanupHelper cleanupHelper;

	// Configure GLFW and create window
	glfwSetErrorCallback( &glfw_callback_error_ );

	glfwWindowHint( GLFW_SRGB_CAPABLE, GLFW_TRUE );
	glfwWindowHint( GLFW_DOUBLEBUFFER, GLFW_TRUE );

	//glfwWindowHint( GLFW_RESIZABLE, GLFW_FALSE );

	glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 4 );
	glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
	glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE );
	glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );

	glfwWindowHint( GLFW_DEPTH_BITS, 24 );

#	if !defined(NDEBUG)
	// When building in debug mode, request an OpenGL debug context. This
	// enables additional debugging features. However, this can carry extra
	// overheads. We therefore do not do this for release builds.
	glfwWindowHint( GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE );
#	endif // ~ !NDEBUG

	GLFWwindow* window = glfwCreateWindow(
		1280,
		720,
		kWindowTitle,
		nullptr, nullptr
	);

	if( !window )
	{
		char const* msg = nullptr;
		int ecode = glfwGetError( &msg );
		throw Error( "glfwCreateWindow() failed with '{}' ({})", msg, ecode );
	}

	GLFWWindowDeleter windowDeleter{ window };


	// Set up event handling
	// TODO: Additional event handling setup
	State_ state{};


	glfwSetWindowUserPointer(window, &state);

	glfwSetKeyCallback(window, &glfw_callback_key_);
	glfwSetCursorPosCallback(window, &glfw_callback_motion_);
	glfwSetMouseButtonCallback(window, &glfw_callback_mouse_button_);

	// Set up drawing stuff
	glfwMakeContextCurrent( window );
	glfwSwapInterval( 1 ); // V-Sync is on.

	// Initialize GLAD
	// This will load the OpenGL API. We mustn't make any OpenGL calls before this!
	if( !gladLoadGLLoader( (GLADloadproc)&glfwGetProcAddress ) )
		throw Error( "gladLoadGLLoader() failed - cannot load GL API!" );

	std::print( "RENDERER {}\n", (char const*)glGetString( GL_RENDERER ) );
	std::print( "VENDOR {}\n", (char const*)glGetString( GL_VENDOR ) );
	std::print( "VERSION {}\n", (char const*)glGetString( GL_VERSION ) );
	std::print( "SHADING_LANGUAGE_VERSION {}\n", (char const*)glGetString( GL_SHADING_LANGUAGE_VERSION ) );

	// Ddebug output
#	if !defined(NDEBUG)
	setup_gl_debug_output();
#	endif // ~ !NDEBUG

	// Global GL state
	OGL_CHECKPOINT_ALWAYS();

	// Load shader program
	ShaderProgram textureProg({
		{ GL_VERTEX_SHADER, "assets/cw2/default.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/default.frag" }
	});

	ShaderProgram nonTextureProg({
		{ GL_VERTEX_SHADER, "assets/cw2/nontexture.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/nontexture.frag" }
	});

	ShaderProgram particleProg({
		{ GL_VERTEX_SHADER, "assets/cw2/particle.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/particle.frag" }
	});

	ShaderProgram fontProg({
		{ GL_VERTEX_SHADER, "assets/cw2/font.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/font.frag" }
	});

	ShaderProgram uiProg({
		{ GL_VERTEX_SHADER, "assets/cw2/ui.vert" },
		{ GL_FRAGMENT_SHADER, "assets/cw2/ui.frag" }
	});

	state.textureProg = &textureProg;
	state.nonTextureProg = &nonTextureProg;
	state.particleProg = &particleProg;

	// TODO: global GL setup goes here
	glEnable(GL_FRAMEBUFFER_SRGB);
	//glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.2f, 0.2f, 0.2f, 0.0f);

	// Settings for point sprites 
	glEnable(GL_PROGRAM_POINT_SIZE);

	OGL_CHECKPOINT_ALWAYS();

	// Get actual framebuffer size.
	// This can be different from the window size, as standard window
	// decorations (title bar, borders, ...) may be included in the window size
	// but not be part of the drawable surface area.
	int iwidth, iheight;
	glfwGetFramebufferSize( window, &iwidth, &iheight );

	glViewport( 0, 0, iwidth, iheight );

	// Other initialization & loading
	OGL_CHECKPOINT_ALWAYS();

	// UI setup
	textRenderer renderer{};
	FONScontext* fs = nullptr;
	int fontNormal = -1;
	UIManager ui;

	init_ui(renderer, fs, fontNormal, ui, fontProg.programId(), uiProg.programId(), iwidth, iheight);

	// Create control buttons
	Button launchButton("Launch");
	launchButton.setSize(200, 50);
	launchButton.onClick = [&state]() {
		if (!state.animation.started) {
			state.animation.started = true;
			state.animation.paused = false;
			state.animation.time = 0.f;
		} else {
			state.animation.paused = !state.animation.paused;
		}
	};

	Button resetButton("Reset");
	resetButton.setSize(200, 50);
	resetButton.onClick = [&state]() {
		state.animation.started = false;
		state.animation.paused = true;
		state.animation.time = 0.f;
		state.animation.currentShipPos = state.animation.spaceshipStartPos;
		state.animation.spaceshipYaw = 0.f;
		state.animation.spaceshipPitch = std::numbers::pi_v<float> / 2.f;
		reset_particles(state.particleSystem);
	};

	init_particle_system(state.particleSystem);

	// Animation state
	auto last = Clock::now();

	OGL_CHECKPOINT_ALWAYS();

	// Load landscape mesh and texture file
	auto landscapeMesh = load_wavefront_obj("assets/cw2/parlahti.obj");
	auto landingPadMesh = load_wavefront_obj("assets/cw2/landingpad.obj");
	GLuint landscapeTexture = load_texture_2d("assets/cw2/L4343A-4k.jpeg");
	GLuint particleTexture = load_texture_2d("assets/cw2/explosion.png");

	auto spaceshipMesh = make_spaceship();

	// Create VAO for the Armadillo
	GLuint landscapeVAO = create_vao(landscapeMesh);
	std::size_t landscapeVertexCount = landscapeMesh.positions.size();

	GLuint landingPadVAO = create_vao(landingPadMesh);
	std::size_t landingPadVertexCount = landingPadMesh.positions.size();

	GLuint spaceshipVAO = create_vao(spaceshipMesh);
	std::size_t spaceshipVertexCount = spaceshipMesh.positions.size();

	GLuint particleVao = create_particle_vao(state.particleSystem);

	SceneAssets assets{
		landscapeVAO, landingPadVAO, spaceshipVAO,
		landscapeTexture,
		landscapeVertexCount, landingPadVertexCount, spaceshipVertexCount
	};

	// Main loop
	while( !glfwWindowShouldClose( window ) )
	{
		ui.mouseClick = false;
		ui.mouseRelease = false;
		glfwPollEvents();

		// Check if window was resized.
		float fbwidth, fbheight;
		{
			int nwidth, nheight;
			glfwGetFramebufferSize( window, &nwidth, &nheight );

			fbwidth = float(nwidth);
			fbheight = float(nheight);

			if( 0 == nwidth || 0 == nheight )
			{
				do
				{
					glfwWaitEvents();
					glfwGetFramebufferSize( window, &nwidth, &nheight );
				} while( 0 == nwidth || 0 == nheight );
			}

			glViewport( 0, 0, nwidth, nheight );
		}

		// Update state
		//TODO: update state
		auto const now = Clock::now();
		float dt = std::chrono::duration_cast<Secondsf>(now - last).count();
		last = now;

		if (state.animation.started && !state.animation.paused) {
			state.animation.time += dt;

			float t = state.animation.time / 10.f;

			if (t > 1.f) {
				t = 1.0f;
				state.animation.paused = true;
			}

			state.animation.currentShipPos = compute_bezier_curve(
				pathP0, pathP1, pathP2, pathP3, t
			);

			Vec3f direction = compute_bezier_tangent(pathP0, pathP1, pathP2, pathP3, t);

			if (length(direction) > 0.001f) {
				direction = normalize(direction);

				float yaw = std::atan2(direction.x, direction.z);
				float pitch = std::asin(direction.y);

				state.animation.spaceshipYaw = yaw;
				state.animation.spaceshipPitch = pitch;
			}

			Mat44f spaceshipModel2World =
				make_translation(state.animation.currentShipPos) *
				make_rotation_y(state.animation.spaceshipYaw) *
				make_rotation_x(-(state.animation.spaceshipPitch - std::numbers::pi_v<float> / 2.f)) *
				make_scaling(2.f, 2.f, 2.f);

			// Transform to world space
			Vec4f worldPos = spaceshipModel2World * localExhaustPos;
			Vec3f exhaustPos = Vec3f{ worldPos.x, worldPos.y, worldPos.z };

			// Exhaust direction (down in local space = negative Y)
			Vec4f localDir = Vec4f{ 0.f, -1.f, 0.f, 0.f };
			Vec4f worldDir = spaceshipModel2World * localDir;
			Vec3f exhaustDir = normalize(Vec3f{ worldDir.x, worldDir.y, worldDir.z });

			update_particles(state.particleSystem, dt, exhaustPos, exhaustDir);
		}

		// Draw scene
		OGL_CHECKPOINT_DEBUG();

		// Clear the color attachment of the framebuffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		if (state.camera.cameraActive) {
			CameraVectors freeCamVectors = compute_camera_vectors(
				state.camera.cameraPosition,
				state.camera.cameraPosition + Vec3f{
					std::cosf(state.camera.theta) * std::sinf(state.camera.phi),
					std::sinf(state.camera.theta),
					std::cosf(state.camera.theta) * std::cosf(state.camera.phi)
				}
			);

			float speed = kMovementPerSecond_ * state.camera.baseSpeed * dt;

			if (state.camera.quickMove)
				speed *= state.camera.fastMult;
			else if (state.camera.slowMove)
				speed *= state.camera.slowMult;

			if (state.camera.moveForward)
				state.camera.cameraPosition += freeCamVectors.forward * speed;
			if (state.camera.moveBackward)
				state.camera.cameraPosition -= freeCamVectors.forward * speed;
			if (state.camera.moveLeft)
				state.camera.cameraPosition -= freeCamVectors.right * speed;
			if (state.camera.moveRight)
				state.camera.cameraPosition += freeCamVectors.right * speed;
			if (state.camera.moveUp)
				state.camera.cameraPosition.y += speed;
			if (state.camera.moveDown)
				state.camera.cameraPosition.y -= speed;
		}

		if (state.splitScreen) {
			int halfWidth = fbwidth / 2;
			render_view(state, 0, 0, halfWidth, fbheight, state.leftCameraMode, particleTexture, particleVao, assets);
			render_view(state, halfWidth, 0, halfWidth, fbheight, state.rightCameraMode, particleTexture, particleVao, assets);
		}
		else {
			CameraResults camResults = get_camera_vectors_for_mode(state, state.cameraMode);
			state.camera.cameraPosition = camResults.cameraPosition;
			render_view(state, 0, 0, fbwidth, fbheight, state.cameraMode, particleTexture, particleVao, assets);
		}

		// Reset viewport to full screen for UI rendering
		glViewport(0, 0, fbwidth, fbheight);

		// text overlay
		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		// Update UI dimensions
		renderer.screenWidth = fbwidth;
		renderer.screenHeight = fbheight;
		ui.width = fbwidth;
		ui.height = fbheight;

		// Render UI
		render_ui(fs, fontNormal, ui, launchButton, resetButton, fbwidth, fbheight, state.animation.currentShipPos.y);

		glEnable(GL_DEPTH_TEST);
		glDisable(GL_BLEND);

		OGL_CHECKPOINT_DEBUG();

		glfwSwapBuffers( window );
	}

	// Cleanup.
	#if !defined(NDEBUG)
		reset_particles(state.particleSystem);

		glDeleteVertexArrays(1, &landscapeVAO);
		glDeleteVertexArrays(1, &landingPadVAO);
		glDeleteVertexArrays(1, &spaceshipVAO);
		glDeleteVertexArrays(1, &particleVao);

		glDeleteTextures(1, &landscapeTexture);
		glDeleteTextures(1, &particleTexture);
	#endif
	return 0;
}
catch( std::exception const& eErr )
{
	std::print( stderr, "Top-level Exception ({}):\n", typeid(eErr).name() );
	std::print( stderr, "{}\n", eErr.what() );
	std::print( stderr, "Bye.\n" );
	return 1;
}

namespace
{
	void glfw_callback_error_( int aErrNum, char const* aErrDesc )
	{
		std::print( stderr, "GLFW error: {} ({})\n", aErrDesc, aErrNum );
	}

	void glfw_callback_key_( GLFWwindow* aWindow, int aKey, int, int aAction, int aMods)
	{
		if( GLFW_KEY_ESCAPE == aKey && GLFW_PRESS == aAction )
		{
			glfwSetWindowShouldClose( aWindow, GLFW_TRUE );
			return;
		}

		if (auto* state = static_cast<State_*>(glfwGetWindowUserPointer(aWindow)))
		{
			// animation controls
			if (GLFW_KEY_F == aKey && aAction == GLFW_PRESS)
			{
				if (!state->animation.started) {
					state->animation.started = true;
					state->animation.paused = false;
					state->animation.time = 0.f;
				}
				else {
					state->animation.paused = !state->animation.paused;
				}
			}

			// reset animation controls
			if (GLFW_KEY_R == aKey && aAction == GLFW_PRESS)
			{
				state->animation.started = false;
				state->animation.paused = true;
				state->animation.time = 0.f;
				state->animation.currentShipPos = state->animation.spaceshipStartPos;

				state->animation.spaceshipYaw = 0.f;
				state->animation.spaceshipPitch = std::numbers::pi_v<float> / 2.f;

				reset_particles(state->particleSystem);
			}

			// splitscreen controls
			if (GLFW_KEY_V == aKey && aAction == GLFW_PRESS)
			{
				state->splitScreen = !state->splitScreen;
			}

			// camera mode controls
			if (GLFW_KEY_C == aKey && aAction == GLFW_PRESS)
			{
				if (state->splitScreen) {
					if (aMods & GLFW_MOD_SHIFT) {
						state->rightCameraMode++;
						if (state->rightCameraMode > 2)
							state->rightCameraMode = 0;
					}
					else {
						state->leftCameraMode++;
						if (state->leftCameraMode > 2)
							state->leftCameraMode = 0;
					}
				}
				else {
					state->cameraMode++;

					if (state->cameraMode > 2)
						state->cameraMode = 0;
				}


				if (state->cameraMode != 0 || state->leftCameraMode != 0 || state->rightCameraMode != 0) 
				{
					state->camera.cameraActive = false;
					glfwSetInputMode(aWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
					state->camera.moveForward = false;
					state->camera.moveBackward = false;
					state->camera.moveLeft = false;
					state->camera.moveRight = false;
					state->camera.moveUp = false;
					state->camera.moveDown = false;
				}
			}

			// lighting controls
			if (GLFW_KEY_1 == aKey && aAction == GLFW_PRESS)
			{
				state->lighting.directLight = !state->lighting.directLight;
			}
			if (GLFW_KEY_2 == aKey && aAction == GLFW_PRESS)
			{
				state->lighting.pointLight1 = !state->lighting.pointLight1;
			}
			if (GLFW_KEY_3 == aKey && aAction == GLFW_PRESS)
			{
				state->lighting.pointLight2 = !state->lighting.pointLight2;
			}
			if (GLFW_KEY_4 == aKey && aAction == GLFW_PRESS)
			{
				state->lighting.pointLight3 = !state->lighting.pointLight3;
			}

			bool isPressed = (GLFW_PRESS == aAction);
			bool isReleased = (GLFW_RELEASE == aAction);

			// speed modifier key handling
			if (GLFW_KEY_LEFT_SHIFT == aKey || GLFW_KEY_RIGHT_SHIFT == aKey)
			{
				if (isPressed) state->camera.quickMove = true;
				else if (isReleased) state->camera.quickMove = false;
			}
			else if (GLFW_KEY_LEFT_CONTROL == aKey || GLFW_KEY_RIGHT_CONTROL == aKey)
			{
				if (isPressed) state->camera.slowMove = true;
				else if (isReleased) state->camera.slowMove = false;
			}

			// movement key handling for active free camera

				if (GLFW_KEY_W == aKey)
				{
					if (isPressed) state->camera.moveForward = true;
					else if (isReleased) state->camera.moveForward = false;
				}
				else if (GLFW_KEY_S == aKey)
				{
					if (isPressed) state->camera.moveBackward = true;
					else if (isReleased) state->camera.moveBackward = false;
				}
				else if (GLFW_KEY_A == aKey)
				{

					if (isPressed) state->camera.moveLeft = true;
					else if (isReleased) state->camera.moveLeft = false;
				}
				else if (GLFW_KEY_D == aKey)
				{
					if (isPressed) state->camera.moveRight = true;
					else if (isReleased) state->camera.moveRight = false;
				}
				else if (GLFW_KEY_Q == aKey)
				{
					if (isPressed) state->camera.moveDown = true;
					else if (isReleased) state->camera.moveDown = false;
				}
				else if (GLFW_KEY_E == aKey)
				{
					if (isPressed) state->camera.moveUp = true;
					else if (isReleased) state->camera.moveUp = false;
				}
		}
	}

	// removes camera flicks by skipping the first mouse frame
	static bool skipNextMouseDelta = false;

	void glfw_callback_motion_(GLFWwindow* aWindow, double aX, double aY)
	{
		if (g_ui) {
			g_ui->mouseX = float(aX);
			g_ui->mouseY = float(aY);
		}

		if (auto* state = static_cast<State_*>(glfwGetWindowUserPointer(aWindow))) {
			if (state->camera.cameraActive)
			{
				if (!skipNextMouseDelta) {
					auto const dx = float(aX - state->camera.lastX);
					auto const dy = float(aY - state->camera.lastY);

					state->camera.phi -= dx * kMouseSensitivity_;
					state->camera.theta -= dy * kMouseSensitivity_;

					// avoid looking too far up or down to avoid instability
					const float maxPitch = 88.0f * std::numbers::pi_v<float> / 180.f;
					if (state->camera.theta > maxPitch)
						state->camera.theta = maxPitch;
					else if (state->camera.theta < -maxPitch)
						state->camera.theta = -maxPitch;
				}
				// removes camera flicks by skipping the first mouse frame
				skipNextMouseDelta = false;
			}
			state->camera.lastX = float(aX);
			state->camera.lastY = float(aY);
		}
	}

	// toggling in and out of free camera mode
	void glfw_callback_mouse_button_(GLFWwindow* aWindow, int aButton, int aAction, int)
	{
		if (aButton == GLFW_MOUSE_BUTTON_LEFT && g_ui) {
			if (aAction == GLFW_PRESS) {
				g_ui->mouseDown = true;
				g_ui->mouseClick = true;
			} else if (aAction == GLFW_RELEASE) {
				g_ui->mouseDown = false;
				g_ui->mouseRelease = true;
			}
		}

		if (aButton == GLFW_MOUSE_BUTTON_RIGHT && aAction == GLFW_PRESS) {
			if (auto* state = static_cast<State_*>(glfwGetWindowUserPointer(aWindow)))
			{
				state->camera.cameraActive = !state->camera.cameraActive;
				if (state->camera.cameraActive)
				{
					glfwSetInputMode(aWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
					// removes camera flicks by skipping the first mouse frame
					skipNextMouseDelta = true;
				}
				else {
					glfwSetInputMode(aWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
					state->camera.moveForward = false;
					state->camera.moveBackward = false;

					state->camera.moveLeft = false;
					state->camera.moveRight = false;
					state->camera.moveUp = false;
					state->camera.moveDown = false;
				}
			}
		}
	}
}

namespace
{
	GLFWCleanupHelper::~GLFWCleanupHelper()

	{
		glfwTerminate();
	}

	GLFWWindowDeleter::~GLFWWindowDeleter()
	{
		if( window )
			glfwDestroyWindow( window );
	}
}

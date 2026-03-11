#include <catch2/catch_amalgamated.hpp>

#include <numbers>

#include "../vmlib/mat44.hpp"

TEST_CASE( "Perspective projection", "[mat44]" )
{
	static constexpr float kEps_ = 1e-6f;

	using namespace Catch::Matchers;

	// "Standard" projection matrix presented in the exercises. Assumes
	// standard window size (e.g., 1280x720).
	//
	// Field of view (FOV) = 60 degrees
	// Window size is 1280x720 and we defined the aspect ratio as w/h
	// Near plane at 0.1 and far at 100
	SECTION( "Standard" )
	{
		auto const proj = make_perspective_projection(
			60.f * std::numbers::pi_v<float> / 180.f,
			1280/float(720),
			0.1f, 100.f
		);

		REQUIRE_THAT( (proj[0,0]), WithinAbs( 0.974279, kEps_ ) );
		REQUIRE_THAT( (proj[0,1]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[0,2]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[0,3]), WithinAbs( 0.f, kEps_ ) );

		REQUIRE_THAT( (proj[1,0]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[1,1]), WithinAbs( 1.732051f, kEps_ ) );
		REQUIRE_THAT( (proj[1,2]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[1,3]), WithinAbs( 0.f, kEps_ ) );

		REQUIRE_THAT( (proj[2,0]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[2,1]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[2,2]), WithinAbs( -1.002002f, kEps_ ) );
		REQUIRE_THAT( (proj[2,3]), WithinAbs( -0.200200f, kEps_ ) );

		REQUIRE_THAT( (proj[3,0]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[3,1]), WithinAbs( 0.f, kEps_ ) );
		REQUIRE_THAT( (proj[3,2]), WithinAbs( -1.f, kEps_ ) );
		REQUIRE_THAT( (proj[3,3]), WithinAbs( 0.f, kEps_ ) );
	}
	SECTION( "Standard" )
	{
		Mat44f perspectiveMatrix = make_perspective_projection( 
			60.f * std::numbers::pi_v<float> / 180.f,
			float(12.3523),
			float(0.0003),
			float(35257.352) 
		);

		Mat44f perspectiveCheck = { {
			float(0.140), 0.f, 0.f, 0.f,
			0.f, float(1.732), 0.f, 0.f,
			0.f, 0.f, float(-1), float(-0.0006),
			0.f, 0.f, -1.f, 0.f
		}};


        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE((std::round(perspectiveCheck[a,b]/0.001) * 0.001) == (std::round(perspectiveMatrix[a,b]/0.001) * 0.001));
            }
        }

	}
}

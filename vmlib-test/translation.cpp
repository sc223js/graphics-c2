#include <catch2/catch_amalgamated.hpp>

#include <numbers>

#include "../vmlib/mat44.hpp"


TEST_CASE( "Translation", "[mat44]"){
    SECTION( "Translate Vec3f" ){

        Mat44f translateMatrixCheck = { {
            1.f, 0.f, 0.f, 20.f,
            0.f, 1.f, 0.f, float(0.00001),
            0.f, 0.f, 1.f, -5.f,
            0.f, 0.f, 0.f, 1.f
        } };

        Vec3f translator = {20, 0.00001, -5};

        Mat44f leftTranslated = make_translation(translator);

        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE(leftTranslated[a,b] == translateMatrixCheck[a,b]);
            }
        }

        Mat44f toBeTranslated = { {
            12.f, 1.f, 65.f, float(0.135),
            0.f, 3.f, 0.f, 0.f,
            6.f, 1.f, float(1.07), -2.f,
            8.f, 8.f, 0.f, 1.f
        }};

        Mat44f translatedMatrix = toBeTranslated * leftTranslated;

        Mat44f translatedCheck = { {
            12.f, 1.f, 65.f, float(-84.86499),
            0.f, 3.f, 0.f, float(0.00003), 
            6.f, 1.f, float(1.07), float(112.65002), 
            8.f, 8.f, 0.f, float(161.00008)
        } };

        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE((std::round(translatedCheck[a,b]/0.001) * 0.001) == (std::round(translatedMatrix[a,b]/0.001) * 0.001));
            }
        }


    }
}

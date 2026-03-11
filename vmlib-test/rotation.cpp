#include <catch2/catch_amalgamated.hpp>

#include <numbers>
#include <iostream>

#include "../vmlib/mat44.hpp"



TEST_CASE( "Rotation", "[Vec44f]"){
    SECTION( "X Rotation pi/2 radians" ){
        Mat44f xRotCheck = {{
            1.f, 0.f, 0.f, 0.f,
            0.f, 0.f, -1.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            0.f, 0.f, 0.f, 1.f,
        }};
        
        Mat44f xRot = make_rotation_x(std::numbers::pi/2);
        
        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE(xRotCheck[a,b] == xRot[a,b]);
            }
        }
    }

    SECTION( "Y Rotation pi/2 radians" ){
        Mat44f yRotCheck = {{
            0.f, 0.f, 1.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            -1.f, 0.f, 0.f, 0.f,
            0.f, 0.f, 0.f, 1.f,
        }};
        
        Mat44f yRot = make_rotation_y(std::numbers::pi/2);
        
        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE(yRotCheck[a,b] == yRot[a,b]);
            }
        }
    }

    SECTION( "Z Rotation pi/2 radians" ){
        Mat44f zRotCheck = {{
            0.f, -1.f, 0.f, 0.f,
            1.f, 0.f, 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f,
        }};
        
        Mat44f zRot = make_rotation_z(std::numbers::pi/2);
        
        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE(zRotCheck[a,b] == zRot[a,b]);
            }
        }
    }

///////////////////////////////////////////////////////////////////////////////////


    SECTION( "X Rotation -pi/3.352 radians" ){
        Mat44f xRotCheck = {{
            1.f, 0.f, 0.f, 0.f,
            0.f, float(0.592023), float(0.805920), 0.f,
            0.f, float(-0.805920), float(0.592023), 0.f,
            0.f, 0.f, 0.f, 1.f,
        }};
        
        Mat44f xRot = make_rotation_x(-(std::numbers::pi/3.352));
        
        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE((std::round(xRotCheck[a,b]/0.001) * 0.001) == (std::round(xRot[a,b]/0.001) * 0.001));
            }
        }
    }

    SECTION( "Y Rotation -pi/3.352 radians" ){
        Mat44f yRotCheck = {{
            float(0.592023), 0.f, float(-0.805920), 0.f,
            0.f, 1.f, 0.f, 0.f,
            float(0.805920), 0.f, float(0.592023), 0.f,
            0.f, 0.f, 0.f, 1.f,
        }};
        
        Mat44f yRot = make_rotation_y(-(std::numbers::pi/3.352));
        
        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE((std::round(yRotCheck[a,b]/0.001) * 0.001) == (std::round(yRot[a,b]/0.001) * 0.001));
            }
        }
    }

    SECTION( "Z Rotation -pi/3.352 radians" ){
        Mat44f zRotCheck = {{
            float(0.592023), float(0.805920), 0.f, 0.f,
            float(-0.805920), float(0.592023), 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f,
        }};
        
        Mat44f zRot = make_rotation_z(-(std::numbers::pi/3.352));
        
        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE((std::round(zRotCheck[a,b]/0.001) * 0.001) == (std::round(zRot[a,b]/0.001) * 0.001));
            }
        }
    }
}
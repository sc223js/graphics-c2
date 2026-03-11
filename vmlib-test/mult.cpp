#include <catch2/catch_amalgamated.hpp>

#include <numbers>

#include "../vmlib/mat44.hpp"
#include <iostream>

TEST_CASE( "Matrix Multiplication", "[mat44]"){
    SECTION( "Matrix * Matrix Positive Integers" ){
        Mat44f left = { {
            5.f, 2.f, 6.f, 1.f,
            0.f, 6.f, 2.f, 0.f,
            3.f, 8.f, 1.f, 4.f,
            1.f, 8.f, 5.f, 6.f
        } };

        Mat44f right = { {
            7.f, 5.f, 8.f, 0.f,
            1.f, 8.f, 2.f, 6.f,
            9.f, 4.f, 3.f, 8.f,
            5.f, 3.f, 7.f, 9.f
        } };

        Mat44f check = { {
            96.f, 68.f, 69.f, 69.f,
            24.f, 56.f, 18.f, 52.f,
            58.f, 95.f, 71.f, 92.f,
            90.f, 107.f, 81.f, 142.f
        } };

        Mat44f R = left * right;

        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                REQUIRE(check[a,b] == R[a,b]);
            }
        }
    }
    
    SECTION( "Matrix * Matrix Positive and Negative Floats" ){
        Mat44f left = { {
            float(1.5), 2.f, 42.f, -5.f, 
            float(-4.13), float(-0.01), 2.f, 4.f, 
            -6.f, float(67.67), 9.f, 0.f, 
            0.f, 0.f, -1.f, float(-1.1)
        } };

        Mat44f right = { {
            7.f, 6.f, float(-4.3), float(2.987654), 
            34.f, float(2.3), -24.f, -0.f, 
            float(4.3), -1.f, -1.f, -1.f, 
            1.f, float(5.4), 53.f, 32.f
        } };


        Mat44f check = { {

            2541/10.f, (-277)/5.f, (-7229)/20.f, (-197518519)/1000000.f, 
            (-333)/20.f, (-5203)/1000.f, 227999/1000.f, 5683049449/50000000.f, 
            57437/25.f, 110641/1000.f, (-40182)/25.f, (-6731481)/250000.f, 
            (-27)/5.f, (-247)/50.f, (-573)/10.f, (-171)/5.f

            
        } };

        Mat44f R = left * right;

        for (int a = 0; a< 4; a++){
            for (int b = 0; b< 4; b++){
                // Everything rounded to 3 decimal places (with high precision float arithmetic it will never be fully accurate)
                REQUIRE((std::round(check[a,b]/0.001) * 0.001) == (std::round(R[a,b]/0.001) * 0.001));
            }
        }
    }

    SECTION( "Matrix * Vector" ){
        Mat44f left = { {
            2.f, -1.f, 3.f, 5.f,
            1.f, 3.f, 0.f, 4.f,
            3.f, 0.f, -1.f, -2.f,
            0.f, 0.f, 0.f, 1.f
        } };

        Vec4f vec = {
            2.f, 
            0.f,
            -1.f, 
            1.f
        };

        Vec4f vecCheck = {
            6.f, 
            6.f,
            5.f, 
            1.f
        };

        Vec4f vecResult = left * vec;

        for (int a = 0; a< 4; a++){
            REQUIRE(vecCheck[a] == vecResult[a]);
        }
    }    
}
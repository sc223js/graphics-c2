#ifndef MAT44_HPP_E7187A26_469E_48AD_A3D2_63150F05A4CA
#define MAT44_HPP_E7187A26_469E_48AD_A3D2_63150F05A4CA
// SOLUTION_TAGS: gl-(ex-[^12]|cw-2|resit)

#include <cmath>
#include <cassert>
#include <cstdlib>

#include "vec3.hpp"
#include "vec4.hpp"

/** Mat44f: 4x4 matrix with floats
 *
 * See vec2f.hpp for discussion. Similar to the implementation, the Mat44f is
 * intentionally kept simple and somewhat bare bones.
 *
 * The matrix is stored in row-major order (careful when passing it to OpenGL).
 *
 * The overloaded operator [] allows access to individual elements. Example:
 *    Mat44f m = ...;
 *    float m12 = m[1,2];
 *    m[0,3] = 3.f;
 *
 * (Multi-dimensionsal subscripts in operator[] is a C++23 feature!)
 *
 * The matrix is arranged as:
 *
 *   ⎛ 0,0  0,1  0,2  0,3 ⎞
 *   ⎜ 1,0  1,1  1,2  1,3 ⎟
 *   ⎜ 2,0  2,1  2,2  2,3 ⎟
 *   ⎝ 3,0  3,1  3,2  3,3 ⎠
 */
struct Mat44f
{
	float v[16];

	constexpr
	float& operator[] (std::size_t aI, std::size_t aJ) noexcept
	{
		assert( aI < 4 && aJ < 4 );
		return v[aI*4 + aJ];
	}
	constexpr
	float const& operator[] (std::size_t aI, std::size_t aJ) const noexcept
	{
		assert( aI < 4 && aJ < 4 );
		return v[aI*4 + aJ];
	}
};

// Identity matrix
constexpr Mat44f kIdentity44f = { {
	1.f, 0.f, 0.f, 0.f,
	0.f, 1.f, 0.f, 0.f,
	0.f, 0.f, 1.f, 0.f,
	0.f, 0.f, 0.f, 1.f
} };

// Common operators for Mat44f.
// Note that you will need to implement these yourself.

constexpr
Mat44f operator*(Mat44f const& aLeft, Mat44f const& aRight) noexcept
{
    Mat44f R = {};
	float sum = 0.f;
	for(int i = 0; i < 4; i++){
		for (int j = 0; j < 4; j++){
			sum=0;
			for(int k = 0; k < 4; k++){
				sum = sum + aLeft[i,k] * aRight[k, j];
			}
			R[i,j] = sum;
		}
	}
    return R;
}

constexpr
Vec4f operator*( Mat44f const& aLeft, Vec4f const& aRight ) noexcept
{
    Vec4f V = {};
	float sum = 0.f;
	for(int i = 0; i < 4; i++){
		sum=0;
		for (int j = 0; j < 4; j++){
			sum = sum + aLeft[i,j] * aRight[j];
		}
		V[i] = sum;
	}
	return V;
}

// Functions:

Mat44f invert( Mat44f const& aM ) noexcept;

inline
Mat44f transpose( Mat44f const& aM ) noexcept
{
	Mat44f ret = {};
	for( std::size_t i = 0; i < 4; ++i )
	{
		for( std::size_t j = 0; j < 4; ++j )
			ret[j,i] = aM[i,j];
	}
	return ret;
}

inline
Mat44f make_rotation_x( float aAngle ) noexcept
{
	float sinCase = std::sinf(aAngle);
    if (std::abs(sinCase) < 1e-7){ sinCase = 0; }

	float cosCase = std::cosf(aAngle);
	if (std::abs(cosCase) < 1e-7){ cosCase = 0; }

	return { {
		1.f,        0.f,       0.f,		 0.f,
		0.f, 		cosCase,  -sinCase,  0.f,
		0.f, 		sinCase,   cosCase,  0.f,
		0.f,        0.f,  	   0.f,		 1.f
	} };
}


inline
Mat44f make_rotation_y( float aAngle ) noexcept
{
	float sinCase = std::sinf(aAngle);
    if (std::abs(sinCase) < 1e-7){ sinCase = 0; }

	float cosCase = std::cosf(aAngle);
	if (std::abs(cosCase) < 1e-7){ cosCase = 0; }

	return { {
		 cosCase, 0.f, sinCase, 0.f,
		 0.f,  	  1.f, 0.f,		0.f,
		-sinCase, 0.f, cosCase, 0.f,
		 0.f,     0.f, 0.f,		1.f
	} };
}

inline
Mat44f make_rotation_z( float aAngle ) noexcept
{
	float sinCase = std::sinf(aAngle);
    if (std::abs(sinCase) < 1e-7){ sinCase = 0; }

	float cosCase = std::cosf(aAngle);
	if (std::abs(cosCase) < 1e-7){ cosCase = 0; }

	return { {
		cosCase, -sinCase, 0.f, 0.f,
		sinCase,  cosCase, 0.f, 0.f,
		0.f,      0.f, 	   1.f, 0.f,
		0.f,      0.f,	   0.f, 1.f
	} };
}

inline
Mat44f make_translation( Vec3f aTranslation ) noexcept
{
	return { {
		1.f, 0.f, 0.f, aTranslation.x,
		0.f, 1.f, 0.f, aTranslation.y,
		0.f, 0.f, 1.f, aTranslation.z,
		0.f, 0.f, 0.f, 1.f
	} };
}
inline
Mat44f make_scaling( float aSX, float aSY, float aSZ ) noexcept
{
	return { {
		aSX, 0.f,      0.f,      0.f,
		0.f,      aSY, 0.f,      0.f,
		0.f,      0.f,      aSZ, 0.f,
		0.f,      0.f,      0.f,      1.f
	} };
}
 
inline
Mat44f make_perspective_projection( float aFovInRadians, float aAspect, float aNear, float aFar ) noexcept
{
	return { {
		1.f / (aAspect * std::tanf(aFovInRadians / 2.f)), 0.f, 0.f, 0.f,
		0.f, 1.f / std::tanf(aFovInRadians / 2.f), 0.f, 0.f,
		0.f, 0.f, -(aFar + aNear) / (aFar - aNear), -(2.f * aFar * aNear) / (aFar - aNear),
		0.f, 0.f, -1.f, 0.f
	} };
}

inline
Mat44f make_orthographic_projection( float aLeft, float aRight, float aBottom, float aTop, float aNear, float aFar ) noexcept
{
	return { {
		2.f / (aRight - aLeft), 0.f, 0.f, -(aRight + aLeft) / (aRight - aLeft),
		0.f, 2.f / (aTop - aBottom), 0.f, -(aTop + aBottom) / (aTop - aBottom),
		0.f, 0.f, -2.f / (aFar - aNear), -(aFar + aNear) / (aFar - aNear),
		0.f, 0.f, 0.f, 1.f
	} };
}

#endif // MAT44_HPP_E7187A26_469E_48AD_A3D2_63150F05A4CA

#ifndef SIMPLE_MESH_HPP_1A2B3C4D
#define SIMPLE_MESH_HPP_1A2B3C4D

#include <glad/glad.h>

#include <vector>

#include "../vmlib/vec2.hpp"
#include "../vmlib/vec3.hpp"

struct SimpleMeshData
{
	std::vector<Vec3f> positions;
	std::vector<Vec3f> colors;
	std::vector<Vec3f> normals;
	std::vector<Vec2f> texcoords;

	std::vector<Vec3f> ambient;
	std::vector<Vec3f> specular; 
	std::vector<float> shininess;
};


SimpleMeshData concatenate(SimpleMeshData, SimpleMeshData const&);

GLuint create_vao(SimpleMeshData const&);

#endif // SIMPLE_MESH_HPP_1A2B3C4D
#include "loadobj.hpp"

#include <rapidobj/rapidobj.hpp>
#include <cassert>

#include <stb_image.h>
#include "../support/error.hpp"

SimpleMeshData load_wavefront_obj(char const* aPath)
{
	auto res = rapidobj::ParseFile(aPath);
	if (res.error)
	{
		throw Error("Failed to load OBJ file '{}': {} (line {})",
			aPath,
			res.error.line,
			res.error.line_num
		);
	}

	rapidobj::Triangulate(res);

	SimpleMeshData ret;

	for (auto const& shape : res.shapes)
	{
		for (std::size_t i = 0; i < shape.mesh.indices.size(); ++i)
		{
			auto const& idx = shape.mesh.indices[i];
			ret.positions.emplace_back(
				Vec3f{
					res.attributes.positions[idx.position_index * 3 + 0],
					res.attributes.positions[idx.position_index * 3 + 1],
					res.attributes.positions[idx.position_index * 3 + 2]
				}
			);

			ret.normals.emplace_back(
				Vec3f{
					res.attributes.normals[idx.normal_index * 3 + 0],
					res.attributes.normals[idx.normal_index * 3 + 1],
					res.attributes.normals[idx.normal_index * 3 + 2]
				}
			);


			ret.texcoords.emplace_back(
				Vec2f{
					res.attributes.texcoords[idx.texcoord_index * 2 + 0],
					res.attributes.texcoords[idx.texcoord_index * 2 + 1],
				}
			);

			auto const& mat = res.materials[shape.mesh.material_ids[i / 3]];
			ret.colors.emplace_back(
				Vec3f{
					mat.diffuse[0],
					mat.diffuse[1],
					mat.diffuse[2]
				}
			);

			ret.ambient.emplace_back(Vec3f{ mat.ambient[0], mat.ambient[1], mat.ambient[2] }); 
			ret.specular.emplace_back(Vec3f{ mat.specular[0], mat.specular[1], mat.specular[2] });
			ret.shininess.emplace_back(mat.shininess);
		}
	}

	return ret;
}

GLuint load_texture_2d(char const* aPath)
{
	assert(aPath);

	stbi_set_flip_vertically_on_load(true);

	int w, h, channels;
	stbi_uc* ptr = stbi_load(aPath, &w, &h, &channels, 4);

	if (!ptr)
		throw Error("Unable to load image ’{}’\n", aPath);

	GLuint tex = 0;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, ptr);
	stbi_image_free(ptr);

	glGenerateMipmap(GL_TEXTURE_2D);

	// Configure texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY, 16.f);
	return tex;
}

#include "cylinder.hpp"

#include <numbers>
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"

SimpleMeshData make_cylinder(bool aCapped, std::size_t aSubdivs, Vec3f aColor, Mat44f aPreTransform)
{
	SimpleMeshData ret;

	float prevY = std::cos(0.f);
	float prevZ = std::sin(0.f);

	for (std::size_t i = 0; i < aSubdivs; ++i)
	{
		float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;

		float y = std::cos(angle);
		float z = std::sin(angle);

		ret.positions.emplace_back(Vec3f{ 0.f, prevY, prevZ });
		ret.positions.emplace_back(Vec3f{ 0.f, y, z });
		ret.positions.emplace_back(Vec3f{ 1.f, prevY, prevZ });

		ret.positions.emplace_back(Vec3f{ 0.f, y, z });
		ret.positions.emplace_back(Vec3f{ 1.f, y, z });
		ret.positions.emplace_back(Vec3f{ 1.f, prevY, prevZ });

		Vec3f n1 = normalize(Vec3f{ 0.f, prevY, prevZ });
		Vec3f n2 = normalize(Vec3f{ 0.f, y, z });

		ret.normals.emplace_back(n1);
		ret.normals.emplace_back(n2);
		ret.normals.emplace_back(n1);

		ret.normals.emplace_back(n2);
		ret.normals.emplace_back(n2);
		ret.normals.emplace_back(n1);

		prevY = y;
		prevZ = z;
	}

	if (aCapped) {
		Vec3f leftCapNormal{ -1.f, 0.f, 0.f };
		for (std::size_t i = 0; i < aSubdivs; ++i)
		{
			float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;
			float y = std::cos(angle);
			float z = std::sin(angle);

			ret.positions.emplace_back(Vec3f{ 0.f, 0.f, 0.f });
			ret.positions.emplace_back(Vec3f{ 0.f, prevY, prevZ });
			ret.positions.emplace_back(Vec3f{ 0.f, y, z });

			ret.normals.emplace_back(leftCapNormal);
			ret.normals.emplace_back(leftCapNormal);
			ret.normals.emplace_back(leftCapNormal);

			prevY = y;
			prevZ = z;
		}

		prevY = std::cos(0.f);
		prevZ = std::sin(0.f);

		Vec3f rightCapNormal{ 1.f, 0.f, 0.f };
		for (std::size_t i = 0; i < aSubdivs; ++i)
		{
			float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;
			float y = std::cos(angle);
			float z = std::sin(angle);

			ret.positions.emplace_back(Vec3f{ 1.f, 0.f, 0.f });
			ret.positions.emplace_back(Vec3f{ 1.f, y, z });
			ret.positions.emplace_back(Vec3f{ 1.f, prevY, prevZ });

			ret.normals.emplace_back(rightCapNormal);
			ret.normals.emplace_back(rightCapNormal);
			ret.normals.emplace_back(rightCapNormal);

			prevY = y;
			prevZ = z;
		}
	}

	Mat33f normalTransform = mat44_to_mat33(transpose(invert(aPreTransform)));


	for (auto& p : ret.positions) {
		Vec4f p4{ p.x, p.y, p.z, 1.f };
		Vec4f t = aPreTransform * p4;

		t /= t.w;
		p = Vec3f{ t.x, t.y, t.z };

	}

	for (auto& n : ret.normals) {
		n = normalize(normalTransform * n);
	}

	ret.colors.resize(ret.positions.size(), aColor);
	ret.ambient.resize(ret.positions.size(), aColor);
	ret.specular.resize(ret.positions.size(), Vec3f{ 1.f, 1.f, 1.f });
	ret.shininess.resize(ret.positions.size(), 32.f);

	return ret;
}

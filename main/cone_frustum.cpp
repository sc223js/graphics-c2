#include "cone_frustum.hpp"

#include <numbers>
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"

SimpleMeshData make_cone_frustum(
	bool aCapped,
	std::size_t aSubdivs,
	float aBottomRadius,
	float aTopRadius,
	Vec3f aColor,
	Mat44f aPreTransform)
{
	SimpleMeshData ret;

	float prevY = std::cos(0.f);
	float prevZ = std::sin(0.f);

	for (std::size_t i = 0; i < aSubdivs; ++i)
	{
		float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;

		float y = std::cos(angle);
		float z = std::sin(angle);

		Vec3f bottomPrev{ 0.f, prevY * aBottomRadius, prevZ * aBottomRadius };
		Vec3f bottomCurr{ 0.f, y * aBottomRadius, z * aBottomRadius };

		Vec3f topPrev{ 1.f, prevY * aTopRadius, prevZ * aTopRadius };
		Vec3f topCurr{ 1.f, y * aTopRadius, z * aTopRadius };

		ret.positions.emplace_back(bottomPrev);
		ret.positions.emplace_back(bottomCurr);
		ret.positions.emplace_back(topPrev);

		ret.positions.emplace_back(bottomCurr);
		ret.positions.emplace_back(topCurr);
		ret.positions.emplace_back(topPrev);

		Vec3f n1 = normalize(Vec3f{ 1.f, prevY, prevZ });
		Vec3f n2 = normalize(Vec3f{ 1.f, y, z });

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
		Vec3f bottomCapNormal { -1.f, 0.f, 0.f };

		for (std::size_t i = 0; i < aSubdivs; ++i)
		{
			float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;
			float y = std::cos(angle);
			float z = std::sin(angle);

			ret.positions.emplace_back(Vec3f{ 0.f, 0.f, 0.f });
			ret.positions.emplace_back(Vec3f{ 0.f, prevY * aBottomRadius, prevZ * aBottomRadius });
			ret.positions.emplace_back(Vec3f{ 0.f, y * aBottomRadius, z * aBottomRadius });

			ret.normals.emplace_back(bottomCapNormal);
			ret.normals.emplace_back(bottomCapNormal);
			ret.normals.emplace_back(bottomCapNormal);

			prevY = y;
			prevZ = z;
		}

		prevY = std::cos(0.f);
		prevZ = std::sin(0.f);
		Vec3f topCapNormal{ 1.f, 0.f, 0.f };

		for (std::size_t i = 0; i < aSubdivs; ++i)
		{
			float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;
			float y = std::cos(angle);
			float z = std::sin(angle);

			ret.positions.emplace_back(Vec3f{ 1.f, 0.f, 0.f });
			ret.positions.emplace_back(Vec3f{ 1.f, y * aTopRadius, z * aTopRadius });
			ret.positions.emplace_back(Vec3f{ 1.f, prevY * aTopRadius, prevZ * aTopRadius });

			ret.normals.emplace_back(topCapNormal);
			ret.normals.emplace_back(topCapNormal);
			ret.normals.emplace_back(topCapNormal);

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
	ret.texcoords.resize(ret.positions.size(), Vec2f{ 0.f, 0.f });
	ret.ambient.resize(ret.positions.size(), aColor);
	ret.specular.resize(ret.positions.size(), Vec3f{ 0.5f, 0.5f, 0.5f });
	ret.shininess.resize(ret.positions.size(), 20.f);

	return ret;
}

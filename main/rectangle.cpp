#include "rectangle.hpp"

#include <numbers>
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"

SimpleMeshData make_rectangle(Vec3f aColor,Mat44f aPreTransform)
{
	SimpleMeshData ret;

	Vec3f v0{ 0.f, 0.f, 0.f };
	Vec3f v1{ 1.f, 0.f, 0.f };
	Vec3f v2{ 1.f, 1.f, 0.f };
	Vec3f v3{ 0.f, 1.f, 0.f };
	Vec3f v4{ 0.f, 0.f, 1.f };
	Vec3f v5{ 1.f, 0.f, 1.f };
	Vec3f v6{ 1.f, 1.f, 1.f };
	Vec3f v7{ 0.f, 1.f, 1.f };

	ret.positions.emplace_back(v4); 
	ret.positions.emplace_back(v5); 
	ret.positions.emplace_back(v6);

	ret.positions.emplace_back(v4);
	ret.positions.emplace_back(v6);
	ret.positions.emplace_back(v7);

	for (int i = 0; i < 6; i++)
		ret.normals.emplace_back(Vec3f{ 0.f, 0.f, 1.f });

	ret.positions.emplace_back(v0);
	ret.positions.emplace_back(v3);
	ret.positions.emplace_back(v2);

	ret.positions.emplace_back(v0);
	ret.positions.emplace_back(v2);
	ret.positions.emplace_back(v1);

	for (int i = 0; i < 6; i++)
		ret.normals.emplace_back(Vec3f{ 0.f, 0.f, -1.f });

	ret.positions.emplace_back(v3);
	ret.positions.emplace_back(v7);
	ret.positions.emplace_back(v6);

	ret.positions.emplace_back(v3);
	ret.positions.emplace_back(v6);
	ret.positions.emplace_back(v2);

	for (int i = 0; i < 6; i++)
		ret.normals.emplace_back(Vec3f{ 0.f, 1.f, 0.f });

	ret.positions.emplace_back(v0);
	ret.positions.emplace_back(v1);
	ret.positions.emplace_back(v5);

	ret.positions.emplace_back(v0);
	ret.positions.emplace_back(v5);
	ret.positions.emplace_back(v4);

	for (int i = 0; i < 6; i++)
		ret.normals.emplace_back(Vec3f{ 0.f, -1.f, 0.f });

	ret.positions.emplace_back(v1);
	ret.positions.emplace_back(v2);
	ret.positions.emplace_back(v6);

	ret.positions.emplace_back(v1);
	ret.positions.emplace_back(v6);
	ret.positions.emplace_back(v5);

	for (int i = 0; i < 6; i++)
		ret.normals.emplace_back(Vec3f{ 1.f, 0.f, 0.f });

	ret.positions.emplace_back(v0);
	ret.positions.emplace_back(v4);
	ret.positions.emplace_back(v7);

	ret.positions.emplace_back(v0);
	ret.positions.emplace_back(v7);
	ret.positions.emplace_back(v3);

	for (int i = 0; i < 6; i++)
		ret.normals.emplace_back(Vec3f{ -1.f, 0.f, 0.f });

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

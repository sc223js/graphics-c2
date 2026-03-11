#include "cone.hpp"
#include <numbers>
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"

SimpleMeshData make_cone(bool aCapped, std::size_t aSubdivisionCount, Vec3f aColor, Mat44f aPreTransform)
{
    SimpleMeshData ret;

    float prevY = std::cos(0.f);
    float prevZ = std::sin(0.f);

    for (std::size_t i = 0; i < aSubdivisionCount; ++i)
    {
        float const angle = (i + 1) / float(aSubdivisionCount) * 2.f * std::numbers::pi_v<float>;
        float y = std::cos(angle);
        float z = std::sin(angle);

        ret.positions.emplace_back(Vec3f{ 1.f, 0.f, 0.f });
        ret.positions.emplace_back(Vec3f{ 0.f, y, z });
        ret.positions.emplace_back(Vec3f{ 0.f, prevY, prevZ });

        float midY = (y + prevY) / 2.f;
        float midZ = (z + prevZ) / 2.f;

        Vec3f sideNormal = normalize(Vec3f{ 1.f, midY, midZ });
        ret.normals.emplace_back(sideNormal);
        ret.normals.emplace_back(sideNormal);
        ret.normals.emplace_back(sideNormal);

        prevY = y;
        prevZ = z;
    }

    if (aCapped) {
        prevY = std::cos(0.f);
        prevZ = std::sin(0.f);

        Vec3f capNormal{ -1.f, 0.f, 0.f };
        for (std::size_t i = 0; i < aSubdivisionCount; ++i)
        {
            float const angle = (i + 1) / float(aSubdivisionCount) * 2.f * std::numbers::pi_v<float>;
            float y = std::cos(angle);
            float z = std::sin(angle);

            ret.positions.emplace_back(Vec3f{ 0.f, 0.f, 0.f });
            ret.positions.emplace_back(Vec3f{ 0.f, prevY, prevZ });
            ret.positions.emplace_back(Vec3f{ 0.f, y, z }); 

            ret.normals.emplace_back(capNormal);
            ret.normals.emplace_back(capNormal);
            ret.normals.emplace_back(capNormal);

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
    ret.specular.resize(ret.positions.size(), Vec3f{ 1.f, 1.f, 1.f });
    ret.shininess.resize(ret.positions.size(), 32.f);
    return ret;
}
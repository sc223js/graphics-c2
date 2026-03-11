#ifndef FRUSTUM_HPP_E4D1E8EC_6CDA_4800_ABDD_264F643AF5DB
#define FRUSTUM_HPP_E4D1E8EC_6CDA_4800_ABDD_264F643AF5DB

#include "simple_mesh.hpp"

#include "../vmlib/vec3.hpp"
#include "../vmlib/mat44.hpp"


SimpleMeshData make_cone_frustum(
    bool aCapped,
    std::size_t aSubdivs,
    float aBottomRadius,
    float aTopRadius,
    Vec3f aColor,
    Mat44f aPreTransform
);

#endif // FRUSTUM_HPP_E4D1E8EC_6CDA_4800_ABDD_264F643AF5DB


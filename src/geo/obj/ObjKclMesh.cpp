#include "geo/obj/ObjKclMesh.hpp"
#include "geo/obj/SphereTest.hpp"
#include <egg/math/eggMatrix.hpp>

using EGG::Matrix34f;
using EGG::Vector3f;

const f32 GeoObj::ObjKclMesh::sMaxTriDistSq = 2400.0f;

extern "C" {
void VEC3_fromCross(Vector3f*, const Vector3f&, const Vector3f&);
}

inline double magnitude(double x) { return __fabs(x); }

namespace GeoObj {

Vector3f ObjKclMesh::calcFaceNormal(const Vector3f& a, const Vector3f& b, const Vector3f& c) {
    Vector3f normal;
    Vector3f first = VEC3_sub(b, a);
    Vector3f second = VEC3_sub(c, a);
    VEC3_fromCross(&normal, first, second);
    normal.normalise();
    return normal;
}

void ObjKclMesh::update() {
    frame++;
    if ((float)frame > magnitude(period)) frame = 0;
    calcHeights();
    calcNormals();
    EGG::Matrix34f_aligned8 matrix, normalMatrix;
    matrix.makeSRT(mScale, getRotation(), mPosition);
    matrix.inverseTransposeTo(normalMatrix);
    for (int i = 0; i < vertexCount; i++) {
        const Vector3f& v = matrix.multVector(vertices[i]);
        worldVertices[i] = v;
    }
    for (int i = 0; i < faceCount; i++) {
        const Vector3f& v = normalMatrix.multVector(normals[i]);
        worldNormals[i] = v;
        worldNormals[i].normalise();
    }
}

} // namespace GeoObj

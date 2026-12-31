#define VEC3_DTOR_INLINE
#include "geo/obj/ObjKclGrid.hpp"
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathTriangular.hpp>

using EGG::Vector3f;

/* The original file starts with this constant, before the colour of the constructor. */
static const float limits[] = {0.0f};
#define ZERO limits[0]
#define TWO_PI 6.2831855f
#define RAD_TO_INDEX 40.743664f

extern "C" {
extern void* lbl_1_data_F1C8[];
extern const char lbl_1_data_2B00[], lbl_1_data_2B24[];
void VWarning(const char*, int, const char*, ...);
float FrSqrt(float);
void fn_1_1714BC(void*);
}

inline double magnitude(double x) { return __fabs(x); }
inline float twoPi() { return 6.2831855f; }
inline float square(float x) { return x * x; }
inline float cosine(float x) { return nw4r::math::CosFIdx(RAD_TO_INDEX * x); }
inline float sine(float x) { return nw4r::math::SinFIdx(RAD_TO_INDEX * x); }

/* waving ground made of columns by rows of quads */
struct ObjWave : GeoObj::ObjKclGrid {
    ObjWave(const System::MapdataGeoObj& arg) : GeoObj::ObjKclGrid(arg, nullptr) {}
    void calcHeights() override;
    void vf124() override;
    int unkF8; // 0xf8
    inline void allocate(int columnCount, int rowCount) {
        columns = columnCount; rows = rowCount;
        faceCount = columns * rows * 2; vertexCount = (columns + 1) * (rows + 1);
        stepX = sizeX / columns; stepZ = sizeZ / rows;
        vertices = new Vector3f[vertexCount]; worldVertices = new Vector3f[vertexCount];
        normals = new Vector3f[faceCount]; worldNormals = new Vector3f[faceCount]; vertexNormals = new Vector3f[vertexCount];
    }
};

#ifdef __MWERKS__
#pragma use_simple_stdpnew on
#endif
inline void* operator new(size_t, void* p) { return p; }

/* ObjGndWave4 */
extern "C" ObjWave* __ct__11ObjGndWave4FRCQ26System13MapdataGeoObj(ObjWave* self, const System::MapdataGeoObj& arg) {
    self = new (self) ObjWave(arg);
    *(void**)self = lbl_1_data_F1C8;
    self->mDirtyFlags |= Object::DIRTY_POSITION;
    float y = self->mPosition.y; self->mPosition.y = 170.0f + y;
    ObjKclGridColor color = {0, 110, 220, 255}; self->color = color;
    self->sizeX = 4800; self->sizeZ = 4800;
    self->unkCC = 1.0f; self->height = 160.0f; self->period = 75.0f; self->length = 1450.0f;
    self->allocate(16, 16);
    fn_1_1714BC(self);
    return self;
}
/* fn_1_17C804, destructor */
extern "C" ObjWave* fn_1_17C804(ObjWave* self, int flag) {
    if (self) {
        *(void**)self = lbl_1_data_F1C8;
        delete[] self->vertices; delete[] self->worldVertices; delete[] self->normals; delete[] self->worldNormals; delete[] self->vertexNormals;
        if (flag > 0) operator delete(self);
    }
    return self;
}

inline float squareRoot(float x) {
    if (!(x >= ZERO)) VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
    return x <= ZERO ? ZERO : x * FrSqrt(x);
}
/* fn_1_17C8A8, wave heights */
extern "C" void fn_1_17C8A8(ObjWave* self) {
    for (int i = 0; i < self->vertexCount; i++) {
        int column = i % (self->columns + 1); int row = i / (self->columns + 1);
        float x = self->stepX * (column - self->columns / 2); float z = self->stepZ * (row - self->rows / 2);
        float distance = squareRoot(x * x + z * z);
        if (distance >= (float)(self->sizeX / 2)) self->vertices[i].y = ZERO;
        else {
            float phase = ((float)self->frame / self->period - distance / self->length) * twoPi();
            float across = cosine(z * (TWO_PI / (1.5f * (float)self->sizeZ)));
            across = 1.0f;
            float along = sine(phase); float amplitude = self->height * across;
            self->vertices[i].y = amplitude * along;
        }
    }
}

/* fn_1_17CB24 */
extern "C" void fn_1_17CB24() {}
/* An inline member of the common class. Every file that uses the class has a copy, and the linker keeps the first one. */
extern "C" __declspec(weak) float getCollisionDiameter__Q26GeoObj11ObjDrivableCFv() { return 5000.0f; }

/* virtual functions */
extern "C" {
ObjWave* fn_1_17C804(ObjWave* self, int flag); void onStart__Q26GeoObj10ObjKclGridFv(); void drawDebug__Q26GeoObj10ObjKclGridFv(); void update__Q26GeoObj10ObjKclGridFv();
void vf18__6ObjectFv(); void updateModel__Q26GeoObj11ObjDrivableFv(); void init__Q26GeoObj11ObjDrivableFv(); void getId__6ObjectCFv();
void getName__6ObjectCFv(); void getPropertiesBitfield__Q26GeoObj10ObjKclGridFv(); void getClipInfo__6ObjectCFv(); void getBrresName__6ObjectCFv();
void getSubFileName__6ObjectCFv(); void getLowModelName__6ObjectCFv(); void getShadowModelName__6ObjectCFv(); void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light(); void loadGraphics__6ObjectFP5Light(); void loadShadow__6ObjectFv(); void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv(); void loadAnimations__6ObjectFv(); void loadCollision__Q26GeoObj10ObjKclGridFv(); void loadRoute__6ObjectFv();
void setVisible__6ObjectFb(); void updateModelMatrix__6ObjectFv(); void updateShadow__6ObjectFv(); void updateCollision__Q26GeoObj10ObjKclGridFv();
void updateModelScale__6ObjectFv(); void updateShadowScale__6ObjectFv(); void getShadowListIdx__6ObjectFv(); void vf84__6ObjectFv();
void resizeEntity__6ObjectFff(); void removeEntity__6ObjectFv(); void disableCollision__6ObjectFv(); void enableCollision__6ObjectFv();
void getEntity__6ObjectCFv(); void getPosition__6ObjectFv(); void hasRandomAnimations__6ObjectFv();
void isMat1Shp1__6ObjectFv(); void usesShadowMatrix__6ObjectFv(); void getDrawPriority__Q26GeoObj11ObjDrivableCFv(); void updateCurrentCollisionScale__Q26GeoObj10ObjKclGridFv();
void initCollision__Q26GeoObj11ObjDrivableFv(); void registerBoxColUnit__Q26GeoObj11ObjDrivableFf(); void checkPointPartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(); void checkPointPartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl();
void checkPointFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(); void checkPointFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(); void checkSpherePartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl(); void checkSpherePartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl();
void checkSphereFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(); void checkSphereFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(); void narrowScopeLocal__Q26GeoObj11ObjDrivableFRCQ23EGG8Vector3ffUlUl(); void checkPointCachedPartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl();
void checkPointCachedPartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(); void checkPointCachedFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(); void checkPointCachedFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(); void checkSphereCachedPartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl();
void checkSphereCachedPartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl(); void checkSphereCachedFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(); void checkSphereCachedFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(); void areItemsAllowed__Q26GeoObj11ObjDrivableFv();
void vf108__Q26GeoObj11ObjDrivableFv(); void calcOtherEntityDistance__Q26GeoObj11ObjDrivableCFPQ25Field15DrivableColInfo(); void calcOtherEntityDistance__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfoRCQ23EGG8Vector3f(); void updateOtherEntityPos__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfoRQ23EGG8Vector3f();
void updateOtherEntityPosWithRot__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfoRQ23EGG8Vector3fRQ23EGG8Vector3f(); void vf11c__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfo(); void fn_1_17C8A8(ObjWave* self); void fn_1_17CB24();
void* lbl_1_data_F1C8[] = {
    0, 0, (void*)fn_1_17C804, (void*)onStart__Q26GeoObj10ObjKclGridFv,
    (void*)drawDebug__Q26GeoObj10ObjKclGridFv, (void*)update__Q26GeoObj10ObjKclGridFv, (void*)vf18__6ObjectFv, (void*)updateModel__Q26GeoObj11ObjDrivableFv,
    (void*)init__Q26GeoObj11ObjDrivableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)getPropertiesBitfield__Q26GeoObj10ObjKclGridFv,
    (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv,
    (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light,
    (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)loadAnimations__6ObjectFv,
    (void*)loadCollision__Q26GeoObj10ObjKclGridFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv,
    (void*)updateShadow__6ObjectFv, (void*)updateCollision__Q26GeoObj10ObjKclGridFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv,
    (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv,
    (void*)getCollisionDiameter__Q26GeoObj11ObjDrivableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv,
    (void*)getDrawPriority__Q26GeoObj11ObjDrivableCFv, (void*)updateCurrentCollisionScale__Q26GeoObj10ObjKclGridFv, (void*)initCollision__Q26GeoObj11ObjDrivableFv, (void*)registerBoxColUnit__Q26GeoObj11ObjDrivableFf,
    (void*)checkPointPartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointPartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl, (void*)checkPointFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl,
    (void*)checkSpherePartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSpherePartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSphereFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl, (void*)checkSphereFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl,
    (void*)narrowScopeLocal__Q26GeoObj11ObjDrivableFRCQ23EGG8Vector3ffUlUl, (void*)checkPointCachedPartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointCachedPartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointCachedFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl,
    (void*)checkPointCachedFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl, (void*)checkSphereCachedPartial__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSphereCachedPartialPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSphereCachedFull__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl,
    (void*)checkSphereCachedFullPush__Q26GeoObj10ObjKclGridFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl, (void*)areItemsAllowed__Q26GeoObj11ObjDrivableFv, (void*)vf108__Q26GeoObj11ObjDrivableFv, (void*)calcOtherEntityDistance__Q26GeoObj11ObjDrivableCFPQ25Field15DrivableColInfo,
    (void*)calcOtherEntityDistance__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfoRCQ23EGG8Vector3f, (void*)updateOtherEntityPos__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfoRQ23EGG8Vector3f, (void*)updateOtherEntityPosWithRot__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfoRQ23EGG8Vector3fRQ23EGG8Vector3f, (void*)vf11c__Q26GeoObj11ObjDrivableFPQ25Field15DrivableColInfo,
    (void*)fn_1_17C8A8, (void*)fn_1_17CB24,
};
}

typedef unsigned int u32; typedef unsigned short u16; typedef float f32; typedef unsigned char u8; typedef int s32;
namespace EGG { struct Vector3f { f32 x, y, z; }; }
namespace Field { struct DrivableColInfo; }
namespace GeoObj {
struct ObjDrivable {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual bool areItemsAllowed();
    virtual f32 vf108();
    virtual void setDistanceCalcBit(Field::DrivableColInfo*);
    virtual void calcOtherEntityDistance(Field::DrivableColInfo*, const EGG::Vector3f&);
    virtual void updateOtherEntityPos(Field::DrivableColInfo*, EGG::Vector3f&);
    virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo*, EGG::Vector3f&, EGG::Vector3f&);
    virtual s32 vf11c(Field::DrivableColInfo*);
};
}
namespace Field {
struct DrivableColInfo {
    u32 flags;
    GeoObj::ObjDrivable* drivable;
    EGG::Vector3f distance;
    void init();
    void set(GeoObj::ObjDrivable* obj, f32 dist);
    void set(GeoObj::ObjDrivable* obj, u16 hitTime, f32 dist);
    bool areItemsAllowed();
    void setDistanceCalcBit();
    void calcDistance(const EGG::Vector3f& pos);
    void updatePosition(EGG::Vector3f& pos);
    void updatePositionAndDirection(EGG::Vector3f& pos, EGG::Vector3f& dir);
    void reset();
    u32 unk_807bd954();
};
}
extern "C" const f32 lbl_1_rodata_16FA0[3];

namespace Field {

void DrivableColInfo::init() {
    f32 z = lbl_1_rodata_16FA0[0];
    flags = 0;
    drivable = 0;
    distance.x = z;
    distance.y = z;
    distance.z = z;
}

void DrivableColInfo::set(GeoObj::ObjDrivable* obj, f32 dist) {
    bool updated;
    if (dist > distance.x) {
        distance.x = dist;
        updated = true;
    } else {
        updated = false;
    }
    if (!updated) return;
    drivable = obj;
    flags |= 1;
}

void DrivableColInfo::set(GeoObj::ObjDrivable* obj, u16 hitTime, f32 dist) {
    bool updated;
    if (dist > distance.x) {
        distance.x = dist;
        updated = true;
    } else {
        updated = false;
    }
    if (!updated) return;
    drivable = obj;
    flags = (flags | 1) & 0xffff;
    flags |= (u32)hitTime << 16;
}

bool DrivableColInfo::areItemsAllowed() {
    return drivable->areItemsAllowed();
}

void DrivableColInfo::setDistanceCalcBit() {
    flags = (flags & ~0x200u) | 0x100u;
    drivable->setDistanceCalcBit(this);
}

void DrivableColInfo::calcDistance(const EGG::Vector3f& pos) {
    flags = (flags & ~0x200u) | 0x100u;
    drivable->calcOtherEntityDistance(this, pos);
}

} // namespace Field

extern "C" {
void fn_1_2AD504(Field::DrivableColInfo* self) {
    self->flags = 0x200;
    GeoObj::ObjDrivable* old = self->drivable;
    *(GeoObj::ObjDrivable**)((u8*)self + 0xc) = old;
    self->drivable = 0;
}

f32 fn_1_2AD520(Field::DrivableColInfo* self) {
    return self->drivable->vf108();
}
}

namespace Field {

void DrivableColInfo::updatePosition(EGG::Vector3f& pos) {
    drivable->updateOtherEntityPos(this, pos);
}

void DrivableColInfo::updatePositionAndDirection(EGG::Vector3f& pos, EGG::Vector3f& dir) {
    drivable->updateOtherEntityPosWithRot(this, pos, dir);
}

void DrivableColInfo::reset() {
    drivable = 0;
    distance.x = lbl_1_rodata_16FA0[0];
    flags &= ~1u;
}

u32 DrivableColInfo::unk_807bd954() {
    return drivable->vf11c(this);
}

} // namespace Field

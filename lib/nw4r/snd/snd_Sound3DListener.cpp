#include "nw4r/math.h"
#include "nw4r/types_nw4r.h"

struct Sound3DListenerRaw {
    nw4r::math::MTX34 mMtx;
    nw4r::math::VEC3 mVelocity;
    f32 mInteriorSize;
    f32 mMaxVolumeDistance;
    f32 mUnitDistance;
    u32 field_0x48;
    u8 mSkipVelocityUpdate;
    u8 pad_0x4D[3];
    u32 field_0x50;
    u32 field_0x54;
};

extern "C" {

Sound3DListenerRaw *Sound3DListener_construct(Sound3DListenerRaw *self) {
    self->mVelocity.x = 0.0f;
    self->mVelocity.y = 0.0f;
    self->mVelocity.z = 0.0f;
    self->mInteriorSize = 1.0f;
    self->mMaxVolumeDistance = 1.0f;
    self->mUnitDistance = 1.0f;
    self->field_0x48 = 0;
    self->mSkipVelocityUpdate = 1;
    self->field_0x50 = 0;
    self->field_0x54 = 0;
    nw4r::math::MTX34Zero(&self->mMtx);
    return self;
}

void Sound3DListener_SetMatrix(Sound3DListenerRaw *self, const nw4r::math::MTX34 &mtx) {
    if (self->mSkipVelocityUpdate) {
        self->mMtx = mtx;
        self->mSkipVelocityUpdate = 0;
    } else {
        nw4r::math::VEC3 oldPos;
        oldPos.x = -(self->mMtx._00 * self->mMtx._03 + self->mMtx._10 * self->mMtx._13 + self->mMtx._20 * self->mMtx._23);
        oldPos.y = -(self->mMtx._01 * self->mMtx._03 + self->mMtx._11 * self->mMtx._13 + self->mMtx._21 * self->mMtx._23);
        oldPos.z = -(self->mMtx._02 * self->mMtx._03 + self->mMtx._12 * self->mMtx._13 + self->mMtx._22 * self->mMtx._23);

        nw4r::math::VEC3 newPos;
        newPos.x = -(mtx._00 * mtx._03 + mtx._10 * mtx._13 + mtx._20 * mtx._23);
        newPos.y = -(mtx._01 * mtx._03 + mtx._11 * mtx._13 + mtx._21 * mtx._23);
        newPos.z = -(mtx._02 * mtx._03 + mtx._12 * mtx._13 + mtx._22 * mtx._23);

        self->mMtx = mtx;
        nw4r::math::VEC3Sub(&self->mVelocity, &newPos, &oldPos);
    }
}

void Sound3DListener_ResetMatrix(Sound3DListenerRaw *self) {
    nw4r::math::MTX34Zero(&self->mMtx);
    self->mVelocity = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    self->mSkipVelocityUpdate = 1;
}

void Sound3DListener_SetInteriorSize(Sound3DListenerRaw *self, f32 size) {
    self->mInteriorSize = size;
}

void Sound3DListener_SetMaxVolumeDistance(Sound3DListenerRaw *self, f32 distance) {
    self->mMaxVolumeDistance = distance;
}

void Sound3DListener_SetUnitDistance(Sound3DListenerRaw *self, f32 distance) {
    self->mUnitDistance = distance;
}

}

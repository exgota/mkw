// EGG's 3D sound actor over nw4r::snd::Sound3DActor.
extern "C" {
extern const unsigned char lbl_802A2700[];
void __ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(
    void* self, void* player, void* manager);
void __dt__Q34nw4r3snd12Sound3DActorFv(void* self, int flag);
void __dl__FPv(void* ptr);
}

struct Audio3DActor {
    const void* mVTable;
    unsigned char mActor[0x50];
    const void* mStartableVTable; // at 0x54
};

extern "C" Audio3DActor* __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(Audio3DActor* self, void* player, void* manager) {
    __ct__Q34nw4r3snd12Sound3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(
        self, player, manager);
    self->mVTable = lbl_802A2700;
    self->mStartableVTable = lbl_802A2700 + 0x1C;
    return self;
}

extern "C" Audio3DActor* Audio3DActor_destroy_80210530(Audio3DActor* self, int flag) {
    if (self != 0) {
        __dt__Q34nw4r3snd12Sound3DActorFv(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

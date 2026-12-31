extern "C" {
extern char lbl_80273808[];

void* ResourceAccessor_destroy(void* self, int flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

void ResourceAccessor_construct(void* self) {
    *(void**)self = lbl_80273808;
}

void* ResourceAccessor_GetFont() {
    return 0;
}
}

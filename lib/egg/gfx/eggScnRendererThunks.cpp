extern "C" {
void* __dt__Q23EGG11ScnRendererFv(void* self, int flag);
void* ScnRenderer_destroy(void* s, int flag) { return __dt__Q23EGG11ScnRendererFv((char*)s - 0xb8, flag); }

void scnProcDraw__Q23EGG11ScnRendererFUs(void*);
void ScnRenderer_draw_thunk(void* s) { scnProcDraw__Q23EGG11ScnRendererFUs((char*)s - 0xb8); }
}

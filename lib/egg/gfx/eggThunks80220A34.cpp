extern "C" {
void DrawPathDOF_getBinaryType(void*);
void DrawPathDOF_getVersion(void*);
void DrawPathDOF_getBinaryType_thunk(void* s) { DrawPathDOF_getBinaryType((char*)s - 0x14); }
void DrawPathDOF_getVersion_thunk(void* s) { DrawPathDOF_getVersion((char*)s - 0x14); }
}

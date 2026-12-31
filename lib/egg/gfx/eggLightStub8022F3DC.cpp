struct V {
  virtual void f0();
};
extern "C" {
void LightMap_doubleMount() {}
void* LightMap_getVersion() { return 0; }
void IBinary_setBinary(V* v) { v->f0(); }
}

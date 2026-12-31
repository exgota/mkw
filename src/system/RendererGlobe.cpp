// Names and layout informed by Pulsar (MIT License): 3D/Scn/Renderer.hpp

#include <rk_types.h>

class Renderer {
public:
  virtual ~Renderer();
  virtual void calc();
  virtual void draw();
  virtual void vf_14(u32 projType, s32 canvasMode);
};

class RendererScreen : public Renderer {
public:
  virtual ~RendererScreen() {}
};

class RendererMenuBase : public RendererScreen {
public:
  virtual ~RendererMenuBase() {}
  virtual void vf_18();
};

class RendererMenu : public RendererMenuBase {
public:
  RendererMenu(u32 arg);
  virtual ~RendererMenu() {}
  virtual void calc();
  virtual void draw();
  virtual void vf_18();
};

class RendererGlobe : public RendererMenu {
public:
  RendererGlobe(u32 arg);
  virtual ~RendererGlobe() {}
};

RendererGlobe::RendererGlobe(u32 arg) : RendererMenu(arg) {}

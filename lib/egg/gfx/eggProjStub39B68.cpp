#include <egg/math/eggVector.hpp>

struct P {
  void* vt;
  unsigned field4;
};
extern "C" {
extern char lbl_802A3D78[];
void fn_80239B68(P* p) {
  p->field4 = 0;
  p->vt = lbl_802A3D78;
}

// Defaults of the class above, in its virtual table.
EGG::Vector2f fn_80239B80() { return EGG::Vector2f::zero; }

EGG::Vector3f fn_80239B94() { return EGG::Vector3f::zero; }
}

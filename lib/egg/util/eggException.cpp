#pragma explicit_zero_data on
extern "C" {
extern const unsigned char lbl_80257658[20] __attribute__((aligned(8))) = {0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03};
extern const unsigned char lbl_8025766C[12] = {0x62, 0x62, 0x6C, 0x6D, 0x00, 0x50, 0x42, 0x4C, 0x4D, 0x00, 0x00, 0x00};
extern const unsigned char lbl_80257678[12] __attribute__((aligned(8))) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02};
extern const unsigned char lbl_80257684[12] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02};
extern const unsigned char lbl_80257690[16] __attribute__((aligned(8))) = {0x62, 0x64, 0x6F, 0x66, 0x00, 0x50, 0x44, 0x4F, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
extern const unsigned char lbl_802576A0[24] __attribute__((aligned(8))) = {0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x05};
extern const unsigned char lbl_802576B8[10] __attribute__((aligned(8))) = {0x64, 0x75, 0x6D, 0x6D, 0x79, 0x5F, 0x74, 0x65, 0x78, 0x00};
}
#pragma explicit_zero_data reset

// On-screen exception handler console.
// Adapted from the CC0 ss EGG eggException.cpp.
#include <egg/util/eggException.hpp>
#include <rvl/gx.h>
#include <rvl/os/os.h>
#include <rvl/os/osError.h>
#include <rvl/vi.h>

struct _GXRenderModeObj;
namespace nw4r {
namespace db {
void DirectPrint_Init();
}
}

namespace nw4r {
namespace db {

using detail::ConsoleHead;
typedef bool (*ExceptionUserCallback)(ConsoleHead*, void*);

ConsoleHead* Console_Create(void* work, u16 width, u16 height, u16 viewLines,
                            u16 priority, u16 attr);
ConsoleHead* Console_Destroy(ConsoleHead* console);
void Console_DrawDirect(ConsoleHead* console);
s32 Console_GetTotalLines(ConsoleHead* console);
void Exception_Init();
ConsoleHead* Exception_SetConsole(ConsoleHead* console,
                                  const _GXRenderModeObj* renderMode);
void Exception_SetUserCallback(ExceptionUserCallback callback, void* arg);

static inline void Console_SetPosition(ConsoleHead* console, s32 x, s32 y) {
  console->viewPosX = x;
  console->viewPosY = y;
}

static inline void Console_SetVisible(ConsoleHead* console, bool visible) {
  console->isVisible = visible;
}

} // namespace db
} // namespace nw4r

namespace EGG {

class Video;

class BaseSystem {
public:
  static BaseSystem* sSystem;
  virtual Video* getVideo();
};

struct VideoView {
  const GXRenderModeObj* mRenderMode;
};

} // namespace EGG

struct MapFileEntry {
  u8 _00[0x10];
  MapFileEntry* mNext;
};

extern "C" {
// Console messages, packed back to back as one table.
extern const char lbl_802576C8[0x38] = "CALLBACK...\n\0"
                                       "No Console\n\0"
                                       "cancel all thread...\n\0"
                                       "done\n";

EGG::Exception* lbl_80386E38;          // sException
nw4r::db::detail::ConsoleHead* lbl_80386E3C; // sConsoleHandle
MapFileEntry* lbl_80386E40;            // sMapFileWorks
u32 lbl_80386E44;                      // sMapFileNumMax
u32 lbl_80386E48;                      // sCurrentMapFileNum
void (*lbl_80386E4C)(KPADStatus*);     // sUserCallbackFunc

extern GXRenderModeObj GXNtsc480Int;
}

static inline void ExceptionWaitTime(u32 time) {
  u32 tick = OSGetTick();
  u32 tick2;
  do {
    tick2 = OSGetTick();
  } while ((tick2 - tick) / (*reinterpret_cast<u32*>(0x800000F8) / 4 / 1000) <
           time);
}

namespace EGG {

bool Exception::ExceptionCallback(nw4r::db::detail::ConsoleHead* console,
                                  void* data) {
  KPADStatus status;
  OSReport(lbl_802576C8);
  if (console == NULL) {
    OSReport(lbl_802576C8 + 0xd);
    return false;
  }
  VISetBlack(0);
  VIFlush();
  OSReport(lbl_802576C8 + 0x19);
  Thread::kandoTestCancelAllThread();
  OSReport(lbl_802576C8 + 0x2f);
  OSDisableInterrupts();
  OSDisableScheduler();
  OSEnableInterrupts();
  if (data != NULL) {
    // Wait for a button sequence before showing the console.
    int index = 0;
    while (static_cast<u16*>(data)[index] != 0) {
      KPADRead(0, &status, 1);
      ExceptionWaitTime(50);
      if (status.trig != 0) {
        index = status.trig & static_cast<u16*>(data)[index] ? index + 1 : 0;
      }
    }
  }
  int start, line, newY, end;
  start = console->ringTopLineCnt;
  console->isVisible = true;
  line = start;
  end = nw4r::db::Console_GetTotalLines(console);
  for (; line < end; line++) {
    console->viewTopLine = line;
    nw4r::db::Console_DrawDirect(console);
    ExceptionWaitTime(250);
  }

  int prevY;
  int newX, prevX;

  newY = start;

  console->viewTopLine = start;
  nw4r::db::Console_DrawDirect(console);
  int userMode = 0;
  while (true) {
    KPADRead(0, &status, 1);
    ExceptionWaitTime(100);
    if (status.trig & 0x8000) {
      userMode = (userMode ^ 1) != 0;
    }
    if (userMode && lbl_80386E4C != NULL) {
      lbl_80386E4C(&status);
      continue;
    }

    prevX = newX = console->viewPosX;
    prevY = newY;

    if (status.hold & 4) {
      newY += 1;
      if (newY > end) {
        newY = end;
      }
    } else if (status.hold & 8) {
      newY -= 1;
      if (newY < start) {
        newY = start;
      }
    } else if (status.hold & 2) {
      newX -= 5;
      if (newX < -150) {
        newX = -150;
      }
    } else if (status.hold & 1) {
      newX += 5;
      if (newX > 10) {
        newX = 10;
      }
    }

    if (newY != prevY || newX != prevX) {
      console->viewPosX = newX;
      console->viewTopLine = newY;
      nw4r::db::Console_DrawDirect(console);
    }
  }
}

} // namespace EGG

extern "C" EGG::Exception* Exception_create(u16 width, u16 height, u16 attr,
                                            EGG::Heap* heap, int mapFileNum) {
  if (lbl_80386E38 == NULL) {
    nw4r::db::Exception_Init();
    nw4r::db::DirectPrint_Init();
    if (heap == NULL) {
      heap = EGG::Heap::getCurrentHeap();
    }
    lbl_80386E38 = new (heap, 4)
        EGG::Exception(width, height, attr, heap, mapFileNum);
  }
  return lbl_80386E38;
}

extern "C" MapFileEntry* Exception_setMapFile(void*, u32, void*) {
  MapFileEntry* entry = &lbl_80386E40[lbl_80386E48];
  entry->mNext = NULL;
  lbl_80386E48++;
  return entry->mNext;
}

extern "C" void Exception_setUserCallBack(void* data) {
  nw4r::db::Exception_SetUserCallback(EGG::Exception::ExceptionCallback, data);
}

namespace EGG {

Exception::~Exception() {
  if (lbl_80386E3C != NULL) {
    nw4r::db::detail::ConsoleHead* handle =
        nw4r::db::Console_Destroy(lbl_80386E3C);
    Heap::free(handle, NULL);
    lbl_80386E3C = NULL;
  }
  if (lbl_80386E40 != NULL) {
    Heap::free(lbl_80386E40, NULL);
    lbl_80386E40 = NULL;
    lbl_80386E44 = 0;
    lbl_80386E48 = 0;
  }
}

Exception::Exception(u16 width, u16 height, u16 attr, Heap* heap,
                     int mapFileNum) {
  void* work = Heap::alloc((width + 1) * height + 0x2C, 4, heap);
  lbl_80386E3C =
      nw4r::db::Console_Create(work, width, height, 18, 0, attr);
  if (lbl_80386E3C == NULL) {
    return;
  }

  const GXRenderModeObj* rmode =
      reinterpret_cast<VideoView*>(BaseSystem::sSystem->getVideo())
          ->mRenderMode;
  if (rmode == NULL) {
    rmode = &GXNtsc480Int;
  }
  nw4r::db::Exception_SetConsole(
      lbl_80386E3C, reinterpret_cast<const _GXRenderModeObj*>(rmode));

  nw4r::db::Console_SetPosition(lbl_80386E3C, 0, 30);
  nw4r::db::Console_SetVisible(lbl_80386E3C, false);

  lbl_80386E44 = mapFileNum;
  lbl_80386E48 = 0;
  lbl_80386E40 = static_cast<MapFileEntry*>(
      Heap::alloc(mapFileNum * sizeof(MapFileEntry), 4, heap));
  nw4r::db::Exception_SetUserCallback(ExceptionCallback, NULL);
}

} // namespace EGG

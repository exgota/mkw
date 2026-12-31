#define NW4R_ENABLE_POINTER_ASSERT
#include <host_system/eggAsyncDvdStatus.hpp>

#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <nw4r/ut/ut_textWriterBase.hpp>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>

extern "C" {
extern u8 lbl_802586A0[];
void GXGetViewportv(f32 view[6]);
void GXGetScissor(u32* x, u32* y, u32* w, u32* h);
}

namespace EGG {

extern const wchar_t sMsgEnInsert[46] =
    L"Please insert the\r\nMario Kart Wii Game Disc.";
extern const wchar_t sMsgEnReadError[102] =
    L"The Game Disc could not be read.\r\nPlease read the \r\nWii Operations Manual for \r\nmore information.";
extern const wchar_t sMsgFrInsert[46] =
    L"Veuillez ins\x00e9" L"rer le disque\r\nMario Kart Wii.";
extern const wchar_t sMsgFrReadError[98] =
    L"Impossible de lire le disque.\r\nVeuillez vous r\x00e9" L"f\x00e9" L"rer au mode\r\nd'emploi Wii pour plus de d\x00e9" L"tails.";
extern const wchar_t sMsgDeInsert[46] =
    L"Bitte schiebe die\r\nMario Kart Wii-Disc ein.";
extern const wchar_t sMsgDeReadError[122] =
    L"Diese Disc kann nicht gelesen\r\nwerden. Bitte lies die Wii-\r\nBedienungsanleitung, um weitere\r\nInformationen zu erhalten.";
extern const wchar_t sMsgItInsert[42] =
    L"Inserisci il disco di Mario Kart Wii.";
extern const wchar_t sMsgItReadError[114] =
    L"Impossibile leggere il disco.\r\nPer maggiori informazioni,\r\nconsulta il manuale di istruzioni\r\ndella console Wii.";
extern const wchar_t sMsgEsInsert[38] =
    L"Inserta el disco de Mario Kart Wii.";
extern const wchar_t sMsgEsReadError[118] =
    L"No se puede leer el disco.\r\nConsulta el manual de\r\ninstrucciones de la consola Wii\r\npara obtener m\x00e1s informaci\x00f3n.";

DvdErrorMessage::DvdErrorMessage() : mFont() {}

DvdErrorMessage::~DvdErrorMessage() {}

// Keep individual language string addresses and the original switch tree.
#pragma push
#pragma pool_data off
#pragma opt_optimizecontrolflow off
void DvdErrorMessage::init() {
  mFont.SetResource(lbl_802586A0);

  switch ((s32)System::SystemManager::sInstance->mLanguage) {
  case System::SystemManager::LANGUAGE_FRENCH:
    mMsgInsert = sMsgFrInsert;
    mMsgReadError = sMsgFrReadError;
    break;
  case System::SystemManager::LANGUAGE_GERMAN:
    mMsgInsert = sMsgDeInsert;
    mMsgReadError = sMsgDeReadError;
    break;
  case System::SystemManager::LANGUAGE_ITALIAN:
    mMsgInsert = sMsgItInsert;
    mMsgReadError = sMsgItReadError;
    break;
  case System::SystemManager::LANGUAGE_SPANISH:
    mMsgInsert = sMsgEsInsert;
    mMsgReadError = sMsgEsReadError;
    break;
  case System::SystemManager::LANGUAGE_ENGLISH:
  default:
    mMsgInsert = sMsgEnInsert;
    mMsgReadError = sMsgEnReadError;
    break;
  }
}
#pragma pop

void DvdErrorMessage::halt() {}

// Preserve the signed range checks before selecting the error message.
#pragma push
#pragma opt_optimizecontrolflow off
void DvdErrorMessage::printError() {
  const wchar_t* msg = nullptr;
  const s32 status = AsyncDvdStatus::sInstance->mStatus;
  if (status >= 1 && status <= 3) {
    goto insert;
  }
  if (status == 4) {
    goto readError;
  }
  goto checkMessage;

insert:
  msg = mMsgInsert;
  goto checkMessage;

readError:
  msg = mMsgReadError;

checkMessage:
  if (msg == nullptr) {
    return;
  }

  u32 sc[4];
  f32 vp[6];
  Mtx44 projMtx;
  Mtx posMtx;

  GXGetViewportv(vp);
  GXGetScissor(&sc[0], &sc[1], &sc[2], &sc[3]);

  const GXRenderModeObj* rmode = System::RKSystem::spInstance->mVideo->getRenderModeObj();
  f32 near = 0.0f;
  f32 far = 1.0f;
  f32 top = 0.5f * -rmode->efb_height;
  f32 bottom = 0.5f * rmode->efb_height;
  f32 left = 0.5f * -rmode->fb_width;
  f32 right = 0.5f * rmode->fb_width;
  if (System::SystemManager::sInstance->mAspectRatio == 1) {
    left *= 832.0f / 608.0f;
    right *= 832.0f / 608.0f;
  }
  C_MTXOrtho(projMtx, top, bottom, left, right, near, far);
  GXSetProjection(&projMtx[0][0], 1);

  GXSetViewport(0.0f, 0.0f, rmode->fb_width, rmode->efb_height, 0.0f, 1.0f);
  GXSetScissor(0, 0, rmode->fb_width, rmode->efb_height);

  PSMTXIdentity(posMtx);
  GXLoadPosMtxImm(posMtx, 0);
  GXSetCurrentMtx(0);

  nw4r::ut::WideTextWriter writer;
  writer.SetFont(mFont);
  writer.SetLineSpace(4.0f);
  writer.SetCharSpace(1.0f);
  writer.SetFontSize(36.0f);
  f32 width = writer.CalcStringWidth(msg);
  f32 height = writer.CalcStringHeight(msg);
  writer.SetTextColor(nw4r::ut::Color(0xFFFFFFFF));
  writer.SetupGX();
  writer.SetCursor(0.5f * -width, 0.5f * -height);
  writer.Print(msg);

  GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
  GXSetScissor(sc[0], sc[1], sc[2], sc[3]);
}
#pragma pop

} // namespace EGG

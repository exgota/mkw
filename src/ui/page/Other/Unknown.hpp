#pragma once

#include <ui/Page.hpp>

// Pages whose members are not known yet. Only the size and the constructor
// address are certain.

namespace UI {

namespace Pages {

class BehindMainMenu : public Page {
public:
  static const PageId id = PAGE_BEHIND_MAIN_MENU;

  BehindMainMenu(); // 805e6b50
  ~BehindMainMenu() override;

  u8 _44[0x29f8 - 0x44];
};
static_assert(sizeof(BehindMainMenu) == 0x29f8);

class RankingBackground : public Page {
public:
  static const PageId id = PAGE_AA;

  RankingBackground(); // 80615044
  ~RankingBackground() override;

  u8 _44[0x33c - 0x44];
};
static_assert(sizeof(RankingBackground) == 0x33c);

class DownloadedGhostManager : public Page {
public:
  static const PageId id = PAGE_RESIDES_BEHIND_0x4F_LOADS_0xB4;

  DownloadedGhostManager(); // 805c57b0
  ~DownloadedGhostManager() override;

  u8 _44[0x2880 - 0x44];
};
static_assert(sizeof(DownloadedGhostManager) == 0x2880);

class DownloadedGhostSelect : public Page {
public:
  static const PageId id = PAGE_MKCHANNEL_DLD_GHOST_LIST;

  DownloadedGhostSelect(); // 805c6c78
  ~DownloadedGhostSelect() override;

  u8 _44[0x1924 - 0x44];
};
static_assert(sizeof(DownloadedGhostSelect) == 0x1924);

class DownloadedGhostErase : public Page {
public:
  static const PageId id = PAGE_MKCHANNEL_ERASE_GHOST;

  DownloadedGhostErase(); // 805c8490
  ~DownloadedGhostErase() override;

  u8 _44[0xc70 - 0x44];
};
static_assert(sizeof(DownloadedGhostErase) == 0xc70);

class PageB7 : public Page {
public:
  static const PageId id = PAGE_B7;

  PageB7(); // 80665a4c
  ~PageB7() override;

  u8 _44[0x58 - 0x44];
};
static_assert(sizeof(PageB7) == 0x58);

class PageB8 : public Page {
public:
  static const PageId id = PAGE_B8;

  PageB8(); // 80665538
  ~PageB8() override;

  u8 _44[0xbb8 - 0x44];
};
static_assert(sizeof(PageB8) == 0xbb8);

class PageB9 : public Page {
public:
  static const PageId id = PAGE_B9;

  PageB9(); // 80665fec
  ~PageB9() override;

  u8 _44[0x7d8 - 0x44];
};
static_assert(sizeof(PageB9) == 0x7d8);

class PageBC : public Page {
public:
  static const PageId id = PAGE_BC;

  PageBC(); // 8067ac00
  ~PageBC() override;

  u8 _44[0x5c - 0x44];
};
static_assert(sizeof(PageBC) == 0x5c);

class PageBD : public Page {
public:
  static const PageId id = PAGE_BD;

  PageBD(); // 80666768
  ~PageBD() override;

  u8 _44[0xa30 - 0x44];
};
static_assert(sizeof(PageBD) == 0xa30);

class PageBE : public Page {
public:
  static const PageId id = PAGE_BE;

  PageBE(); // 806672a4
  ~PageBE() override;

  u8 _44[0x2a3c - 0x44];
};
static_assert(sizeof(PageBE) == 0x2a3c);

class MessageBoardInvitation : public Page {
public:
  static const PageId id = PAGE_MESSAGE_BOARD_INVITATION;

  MessageBoardInvitation(); // 80667f24
  ~MessageBoardInvitation() override;

  u8 _44[0x8a0 - 0x44];
};
static_assert(sizeof(MessageBoardInvitation) == 0x8a0);

} // namespace Pages

} // namespace UI

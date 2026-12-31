#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemSlot.hpp"
#include "net/packets/ITEM.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"

namespace Item {

ItemRoulette::ItemRoulette() { mPullCount = 0; }

void ItemRoulette::reset() { clear(); }

void ItemRoulette::init(ItemPlayer* player) {
  mPlayer = player;
  clear();
}

void ItemRoulette::start(u16 itemBoxType, u8 position, bool isHuman, bool isShort) {
  bool isOnline = RaceGlobals::isOnline;
  bool anyPosition = itemBoxType == 255;
  if (anyPosition) {
    itemBoxType = 0;
  }
  if (RaceGlobals::isTimeTrial || mState != STATE_IDLE || mActiveItem != ITEM_NONE) {
    return;
  }
  if (isOnline) {
    System::RaceManagerPlayer* player =
        System::RaceManager::spInstance->players[mPlayer->mPlayerIdx];
    if (player->flags & System::DISCONNECTED) {
      return;
    }
  }
  if (isOnline && !RaceGlobals::isBattle) {
    mPullCount++;
  }

  if (isOnline) {
    mDuration = 184;
    mSpeed = 1.1f;
  } else if (isShort) {
    mDuration = 45;
    mSpeed = 0.17f;
  } else {
    mDuration = 184;
    mSpeed = 1.1f;
  }

  bool hasTripleItem = mPlayer->hasTripleItem(true);
  if (!hasTripleItem && isOnline) {
    ItemPlayer* other = ItemManager::spInstance->getOtherPlayer(mPlayer->mPlayerIdx);
    if (other && other->hasTripleItem(false)) {
      hasTripleItem = true;
    }
  }

  // Online, every other pull from the 16th on and all from the 21st on are mushrooms.
  if (mPullCount >= 21 || (mPullCount >= 16 && !(mPullCount & 1))) {
    mDecidedItem = ITEM_MUSHROOM;
  } else {
    mDecidedItem =
        ItemSlotTable::spInstance->decideItem(itemBoxType, position, isHuman, hasTripleItem, mPlayer);
  }
  if (!RaceGlobals::isOnline && !ItemManager::hasCapacity(mDecidedItem)) {
    if (mDecidedItem != ITEM_TRIPLE_MUSHROOM) {
      mDecidedItem = ITEM_MUSHROOM;
    }
    mForcedByCapacity = true;
  }

  mState = STATE_SPINNING;
  mTimer = 0;
  mProgress = 0.0f;
  mSetting = itemBoxType;
  mPosition = position;
  mAnyPosition = anyPosition;
  mShort = isShort;
  ItemId next = ItemSlotTable::spInstance->decideRouletteItem(itemBoxType, position, mNextItem, anyPosition);
  mCurrentItem = mNextItem;
  mNextItem = next;
  if (isOnline) {
    Net::ITEMHandler::getInstance()->setItem(mPlayer->mPlayerIdx, mDecidedItem);
    mNotifyNet = true;
  }
}

void ItemRoulette::restart() {
  if (mState != STATE_IDLE) {
    clear();
  } else if (mPlayer->mInventory.mItem != ITEM_NONE) {
    mPlayer->mInventory.discard(true);
  }
  mState = STATE_SPINNING;
  mTimer = 0;
  mDuration = 184;
  mCurrentItem = ITEM_NONE;
  mActiveItem = ITEM_NONE;
  mDecidedItem = ITEM_NONE;
  mNotifyNet = true;
}

void ItemRoulette::finish() {
  if (RaceGlobals::isOnline) {
    Net::ITEMHandler::getInstance()->onRouletteEnd(mPlayer->mPlayerIdx, mDecidedItem);
  }
  clear();
}

void ItemRoulette::stop() { clear(); }

bool ItemRoulette::calc() {
  mTimer++;
  if (mNextItem != ITEM_NONE) {
    mSpeed *= 0.9675f;
    mSpeed += 0.002f;
    mProgress += mSpeed;
  }

  switch (mState) {
  case STATE_SPINNING: {
    if (mProgress >= 1.0f) {
      mProgress -= 1.0f;
      nextRandomItem();
    }
    if (mNotifyNet) {
      u8 playerIdx = mPlayer->mPlayerIdx;
      if (!Net::ITEMHandler::getInstance()->isItemNew(playerIdx)) {
        mNotifyNet = false;
        if (Net::ITEMHandler::getInstance()->getStoredItem(playerIdx) == ITEM_NONE) {
          if (mDecidedItem != ITEM_TRIPLE_MUSHROOM) {
            mDecidedItem = ITEM_MUSHROOM;
          }
          mForcedByCapacity = true;
        }
      }
      return false;
    }
    if (mTimer > mDuration || canStopEarly(mTimer)) {
      mState = STATE_STOPPING;
    }
    break;
  }
  case STATE_STOPPING:
    if (mProgress >= 1.0f) {
      if (mNextItem != mDecidedItem) {
        mProgress -= 1.0f;
        nextDecidedItem();
      } else {
        mProgress = 0.0f;
        mCurrentItem = mNextItem;
        mNextItem = ITEM_NONE;
        return true;
      }
    }
    break;
  }
  return false;
}

void ItemRoulette::nextRandomItem() {
  ItemId next = ItemSlotTable::spInstance->decideRouletteItem(mSetting, mPosition, mNextItem, mAnyPosition);
  mCurrentItem = mNextItem;
  mNextItem = next;
}

void ItemRoulette::nextDecidedItem() {
  mCurrentItem = mNextItem;
  mNextItem = mDecidedItem;
}

void ItemRoulette::forceItem(ItemId itemId) { mActiveItem = itemId; }

void ItemRoulette::cancel() {
  if (RaceGlobals::isOnline) {
    Net::ITEMHandler::getInstance()->removeItem(mPlayer->mPlayerIdx, mDecidedItem);
  }
  clear();
}

} // namespace Item

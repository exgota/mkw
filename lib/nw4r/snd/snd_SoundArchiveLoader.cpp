#include "nw4r/snd/snd_SoundArchiveLoader.h"

#include "nw4r/snd/snd_SoundArchive.h"
#include "nw4r/snd/snd_SoundMemoryAllocatable.h"
#include "nw4r/types_nw4r.h"
#include "nw4r/ut/ut_FileStream.h"
#include "rvl/OS/OSMutex.h"

namespace nw4r {
namespace snd {
namespace detail {

SoundArchiveLoader::SoundArchiveLoader(const SoundArchive& rArchive)
    : mArc(rArchive), mStream(NULL) {
    OSInitMutex(&mMutex);
}

SoundArchiveLoader::~SoundArchiveLoader() {}

void* SoundArchiveLoader::LoadGroup(u32 id,
                                    SoundMemoryAllocatable* pAllocatable,
                                    void** ppWaveBuffer, u32 blockSize) {
    ut::detail::AutoLock<OSMutex> lock(mMutex);

    FileStreamHandle groupHandle(
        mArc.detail_OpenGroupStream(id, mStreamArea, sizeof(mStreamArea)));

    if (!groupHandle) {
        return NULL;
    }

    if (!groupHandle->CanSeek() || !groupHandle->CanRead()) {
        return NULL;
    }

    void* pGroupBuffer = pAllocatable->Alloc(groupHandle->GetSize());
    if (pGroupBuffer == NULL) {
        return NULL;
    }

    mStream = groupHandle.GetFileStream();

    if (blockSize == 0) {
        s32 bytesRead = groupHandle->Read(pGroupBuffer, groupHandle->GetSize());

        if (bytesRead < 0) {
            mStream = NULL;
            return NULL;
        }
    } else {
        u8* pReadPtr = static_cast<u8*>(pGroupBuffer);
        u32 bytesLeft = groupHandle->GetSize();

        while (bytesLeft) {
            s32 bytesRead =
                groupHandle->Read(pReadPtr, ut::Min(blockSize, bytesLeft));

            if (bytesRead < 0) {
                mStream = NULL;
                return NULL;
            }

            if (bytesLeft > bytesRead) {
                bytesLeft -= bytesRead;
                pReadPtr += bytesRead;
            } else {
                bytesLeft = 0;
            }
        }
    }

    mStream = NULL;

    SoundArchive::GroupInfo groupInfo;
    if (!mArc.detail_ReadGroupInfo(id, &groupInfo)) {
        return NULL;
    }

    if (groupInfo.waveDataSize != 0) {
        FileStreamHandle waveHandle(mArc.detail_OpenGroupWaveDataStream(
            id, mStreamArea, sizeof(mStreamArea)));

        if (!waveHandle) {
            return NULL;
        }

        if (!waveHandle->CanSeek() || !waveHandle->CanRead()) {
            return NULL;
        }

        void* pWaveBuffer = pAllocatable->Alloc(waveHandle->GetSize());
        if (pWaveBuffer == NULL) {
            return NULL;
        }

        mStream = waveHandle.GetFileStream();

        if (blockSize == 0) {
            s32 bytesRead =
                waveHandle->Read(pWaveBuffer, waveHandle->GetSize());

            if (bytesRead < 0) {
                mStream = NULL;
                return NULL;
            }
        } else {
            u8* pReadPtr = static_cast<u8*>(pWaveBuffer);
            u32 bytesLeft = waveHandle->GetSize();

            while (bytesLeft) {
                s32 bytesRead =
                    waveHandle->Read(pReadPtr, ut::Min(blockSize, bytesLeft));

                if (bytesRead < 0) {
                    mStream = NULL;
                    return NULL;
                }

                if (bytesLeft > bytesRead) {
                    bytesLeft -= bytesRead;
                    pReadPtr += bytesRead;
                } else {
                    bytesLeft = 0;
                }
            }
        }

        mStream = NULL;

        if (ppWaveBuffer != NULL) {
            *ppWaveBuffer = pWaveBuffer;
        }
    } else if (ppWaveBuffer != NULL) {
        *ppWaveBuffer = NULL;
    }

    return pGroupBuffer;
}

s32 SoundArchiveLoader::ReadFile(u32 id, void *dst, s32 size, s32 offset) {
    ut::detail::AutoLock<OSMutex> lock(mMutex);

    FileStreamHandle fileHandle(mArc.detail_OpenFileStream(id, mStreamArea, sizeof(mStreamArea)));
    if (!fileHandle)
        return -1;

    if (!fileHandle->CanSeek() || !fileHandle->CanRead())
        return -1;

    fileHandle->Seek(offset, ut::FileStream::SEEKORG_BEG);
    mStream = fileHandle.GetFileStream();
    s32 read = mStream->Read(dst, ut::RoundUp(size, 32));
    mStream = NULL;
    if (read < 0)
        return -1;

    return size;
}

void *SoundArchiveLoader::LoadFile(u32 id, SoundMemoryAllocatable* pAllocatable) {
    SoundArchive::FileInfo info;
    if (!mArc.detail_ReadFileInfo(id, &info))
        return NULL;

    u32 size = info.fileSize;
    if (size == 0)
        return NULL;

    void *buf = pAllocatable->Alloc(size);
    if (buf == NULL)
        return NULL;

    if (ReadFile(id, buf, size, 0) != size) {
        return NULL;
    }
    DCStoreRange(buf, size);
    return buf;
}

} // namespace detail
} // namespace snd
} // namespace nw4r

extern "C" nw4r::ut::FileStream* SoundArchive_OpenFileWaveDataStream(
    const nw4r::snd::SoundArchive* arc, u32 id, void* buf, s32 size);
extern "C" s32 SoundArchiveLoader_ReadWaveDataFile(
    nw4r::snd::detail::SoundArchiveLoader* self, u32 id, void* dst, s32 size, s32 offset);
extern "C" void* SoundArchiveLoader_LoadWaveDataFile(
    nw4r::snd::detail::SoundArchiveLoader* self, u32 id,
    nw4r::snd::SoundMemoryAllocatable* pAllocatable);

namespace nw4r {
namespace snd {
namespace detail {

struct SoundArchiveLoaderFriend {
    static inline OSMutex& Mutex(SoundArchiveLoader* self) { return self->mMutex; }
    static inline const SoundArchive& Arc(SoundArchiveLoader* self) { return self->mArc; }
    static inline u8* StreamArea(SoundArchiveLoader* self) { return self->mStreamArea; }
    static inline ut::FileStream*& Stream(SoundArchiveLoader* self) { return self->mStream; }
};

} // namespace detail
} // namespace snd
} // namespace nw4r

extern "C" s32 SoundArchiveLoader_ReadWaveDataFile(
    nw4r::snd::detail::SoundArchiveLoader* self, u32 id, void* dst, s32 size, s32 offset) {
    using namespace nw4r::snd::detail;
    nw4r::ut::detail::AutoLock<OSMutex> lock(SoundArchiveLoaderFriend::Mutex(self));

    FileStreamHandle fileHandle(SoundArchive_OpenFileWaveDataStream(
        &SoundArchiveLoaderFriend::Arc(self), id,
        SoundArchiveLoaderFriend::StreamArea(self), 512));
    if (!fileHandle) {
        return -1;
    }

    if (!fileHandle->CanSeek() || !fileHandle->CanRead()) {
        return -1;
    }

    s32 rem = fileHandle->GetSize() - offset;
    if (size > rem) {
        size = rem;
    }

    fileHandle->Seek(offset, nw4r::ut::FileStream::SEEKORG_BEG);
    SoundArchiveLoaderFriend::Stream(self) = fileHandle.GetFileStream();
    s32 read = SoundArchiveLoaderFriend::Stream(self)->Read(dst, size);
    if (read < 0) {
        SoundArchiveLoaderFriend::Stream(self) = NULL;
        return 0;
    }

    SoundArchiveLoaderFriend::Stream(self) = NULL;
    return size;
}

extern "C" void* SoundArchiveLoader_LoadWaveDataFile(
    nw4r::snd::detail::SoundArchiveLoader* self, u32 id,
    nw4r::snd::SoundMemoryAllocatable* pAllocatable) {
    using namespace nw4r::snd::detail;
    nw4r::snd::SoundArchive::FileInfo info;
    if (!SoundArchiveLoaderFriend::Arc(self).detail_ReadFileInfo(id, &info)) {
        return NULL;
    }

    u32 size = info.waveDataFileSize;
    if (size == 0) {
        return NULL;
    }

    void* buf = pAllocatable->Alloc(size);
    if (buf == NULL) {
        return NULL;
    }

    if (SoundArchiveLoader_ReadWaveDataFile(self, id, buf, size, 0) != size) {
        return NULL;
    }
    DCStoreRange(buf, size);
    return buf;
}

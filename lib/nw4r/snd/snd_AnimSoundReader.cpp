/* Only implemented to the extent necessary to match data sections. */

#include "nw4r/snd/snd_AnimSound.h"

#include "common.h" // nullptr
#include "nw4r/snd/snd_SoundArchive.h"
#include "nw4r/snd/snd_Util.h"
#include "nw4r/ut/ut_binaryFileFormat.h"

namespace nw4r {
namespace snd {
namespace detail {

template <typename T>
static inline T *GetEventData(const Util::DataRef<T> &ref, void *baseAddress) {
    return static_cast<T *>(Util::GetDataRefAddressImpl(static_cast<Util::RefType>(ref.refType),
                                                        ref.value, baseAddress));
}

bool IsValidFileHeader(const void *data) {
    ut::BinaryFileHeader const *fileHeader = static_cast<ut::BinaryFileHeader const *>(data);

    if (fileHeader->signature != AnimSoundFile::SIGNATURE_FILE) {
        return false;
    }

    if (fileHeader->version < AnimSoundFile::FILE_VERSION) {
        return false;
    }

    if (fileHeader->version > AnimSoundFile::FILE_VERSION) {
        return false;
    }

    return true;
}

} // namespace detail
} // namespace snd
} // namespace nw4r

// Resolves every event's sound label to a sound ID and stores it in the event.
extern "C" void detail_WriteSoundId(void *data, const nw4r::snd::SoundArchive &archive) {
    using namespace nw4r;
    using namespace nw4r::snd::detail;

    if (data == NULL) {
        return;
    }

    if (!IsValidFileHeader(data)) {
        return;
    }

    AnimSoundFile::Header *header = static_cast<AnimSoundFile::Header *>(data);
    AnimSoundFile::Block *const block =
        static_cast<AnimSoundFile::Block *>(ut::AddOffsetToPtr(data, header->blockOffset));
    AnimSoundFile::EventTable *table = GetEventData(block->eventTable, &block->duration);

    for (u32 i = 0; i < table->eventRef.count; i++) {
        AnimEvent *event = GetEventData(table->eventRef.item[i].event, &block->duration);
        event->soundId = archive.ConvertLabelStringToSoundId(event->GetSoundLabel());
    }
}

namespace nw4r {
namespace snd {
namespace detail {

AnimSoundFileReader::AnimSoundFileReader() : mpHeader(NULL) {}

bool AnimSoundFileReader::Setup(const void *buf) {
    if (!IsValidFileHeader(buf)) {
        return false;
    }
    mpHeader = static_cast<const AnimSoundFile::Header *>(buf);
    mpBlock = static_cast<const AnimSoundFile::Block *>(ut::AddOffsetToPtr(buf, mpHeader->blockOffset));
    return true;
}

void AnimSoundFileReader::Shutdown() {
    mpHeader = NULL;
    mpBlock = NULL;
}

u32 AnimSoundFileReader::GetEventCount() const {
    const AnimSoundFile::EventTable *event = GetEventTable();
    return event->eventRef.count;
}

const AnimEventRef *AnimSoundFileReader::GetEventRef(u32 id) const {
    const AnimSoundFile::EventTable *event = GetEventTable();
    return &event->eventRef.item[id];
}

const AnimSoundFile::EventTable *AnimSoundFileReader::GetEventTable() const {
    if (mpBlock == NULL) {
        return NULL;
    }
    return Util::GetDataRefAddress0(mpBlock->eventTable, &mpBlock->duration);
}

const AnimEvent *AnimSoundFileReader::GetEvent(const AnimEventRef *ref) const {
    if (ref == NULL) {
        return NULL;
    }
    const AnimSoundFile::EventTable *event = GetEventTable(); // unused
    return Util::GetDataRefAddress0(ref->event, &mpBlock->duration);
}

} // namespace detail
} // namespace snd
} // namespace nw4r

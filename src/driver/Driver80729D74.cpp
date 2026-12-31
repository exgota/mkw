#include <rk_types.h>

namespace Item {
class PowManager {
public:
    static PowManager* spInstance;
    void calc();
    void start(u8 arg);
    void removeAll();
};
} // namespace Item

extern "C" {

// 0x80729d74 (0xCB)
void fn_1_2199C0() {
    Item::PowManager::spInstance->calc();
}

// 0x80729d80 (0x10B)
void fn_1_2199CC(u8 arg) {
    Item::PowManager::spInstance->start(arg);
}

// 0x80729d90 (0xCB)
void fn_1_2199DC() {
    Item::PowManager::spInstance->removeAll();
}

} // extern "C"

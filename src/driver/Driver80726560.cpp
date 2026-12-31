#include <kart/KartObjectProxy.hpp>
#include <kart/KartState.hpp>

extern "C" {

// 0x80726560 (0x14B) | KartAIController::IsInABill
bool AI_isInABill(const Kart::KartObjectProxy* self) {
    return self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET);
}

} // extern "C"

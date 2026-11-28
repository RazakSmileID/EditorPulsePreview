#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/AudioEffectsLayer.hpp>

// NOTE: Anggota `m_unk1c0` (CCArray berisi pasangan waktu/efek audio) sudah tidak
// ada di bindings GD 2.2091. Di layout lama, array ini letaknya tepat sebelum
// `m_timeElapsed`, jadi alamatnya dihitung dari sana.
inline cocos2d::CCArray* getAudioVars(AudioEffectsLayer* layer) {
    if (!layer) return nullptr;

    const auto addr = reinterpret_cast<uintptr_t>(&layer->m_timeElapsed) - sizeof(void*);
    const auto ptr = *reinterpret_cast<uintptr_t*>(addr);

    // pengecekan dasar: bukan null, rata 8 byte, dan masih di rentang alamat user-space
    if (ptr < 0x10000 || (ptr & 0x7) != 0 || ptr >= 0x0000800000000000ULL) return nullptr;

    return reinterpret_cast<cocos2d::CCArray*>(ptr);
}

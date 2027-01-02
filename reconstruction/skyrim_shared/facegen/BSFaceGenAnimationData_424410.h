// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Base form: shared header generated/crashlogger_pdb/types/NiExtraData.h for NiExtraData.
// BSFaceGenAnimationData, BSFaceGenAnimationData::transitionTargetKeyFrame, ::expressionKeyFrame, ::unk040, ::modifierKeyFrame, ::phenomeKeyFrame, ::customKeyFrame, ::unk0C0, ::unk0E0, ::unk100, ::unk120, ::unk140, ::unk160, ::unk218, ::unk21A, ::unk21B, ::exprOverride, ::unk228, a_resetCustom: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSFaceGenAnimationData::Reset, ::unk215, ::unk216, ::unk217, ::unk21F, ::lock, BSFaceGenKeyframe424410::type, BSFaceGenKeyframeMultiple424410::values, ::count, ::isUpdated: CRASHLOGGER_PDB(59818@2026.10.24)
// GetCurrentThreadId: Win32 API (kernel32.dll)
// BSFaceGenAnimationData::Function424410, ::Function4246c0, ::Function4249c0, BSFaceGenKeyframe424410, ::Unk_01, ::Unk_02, ::Unk_03, ::Unk_04, ::unk0C, BSFaceGenKeyframeMultiple424410, ::Function430870, Entry424410, EntryHandle424410, ::entry, SpinLock424410, ::owner, ::depth, ::Lock, ::Unlock, Function246fe0, kExpressionCount, a_entry, a_other, old, a_enable, a_instant, a_duration, a_resetExpressions, a_resetModifiers, a_blink, a_values, a_flag, a_value, a_spins: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>
#include "generated/crashlogger_pdb/types/NiExtraData.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// guess: the number of values that an expression has
constexpr std::uint32_t kExpressionCount = 17;

struct Entry424410;
// noexcept: the EntryHandle424410 cleanup is live across the release call and later calls keep the exception-table entry present; the merged body of Function246fe0 (and Obj246e80) only performs atomic operations, takes a spin lock, and links a node, so nothing in it can throw.
void Function246fe0(Entry424410* a_entry) noexcept;  // callee at 0x246fe0

// Holds one reference to a queued entry.
class EntryHandle424410
{
public:
    // Takes over a reference held by the caller.
    explicit EntryHandle424410(Entry424410* a_entry) : entry(a_entry) {}
    // Releases the held reference.
    ~EntryHandle424410() { Function246fe0(entry); }

    // Transfers ownership from a_other and releases the previously held entry.
    EntryHandle424410& operator=(EntryHandle424410&& a_other)
    {
        if (entry != a_other.entry) {
            Entry424410* const old = entry;
            entry = a_other.entry;
            a_other.entry = nullptr;
            Function246fe0(old);
        }
        return *this;
    }

    Entry424410* entry;  // 00
};
static_assert(sizeof(EntryHandle424410) == 0x8, "EntryHandle424410 size");

struct SpinLock424410
{
    unsigned long owner;
    long          depth;

    void Lock(std::uint32_t a_spins);  // callee at 0x1b4d80
    // Releases one lock depth if held by the calling thread.
    void Unlock()
    {
        _mm_lfence();  // order load before owner check
        if (owner == GetCurrentThreadId()) {
            if (depth == 1) {
                owner = 0;
                _mm_mfence();  // publish owner release before depth clear
                _InterlockedCompareExchange(&depth, 0, 1);  // atomic release of final lock depth
            } else {
                _InterlockedDecrement(&depth);  // atomic decrement for nested unlock
            }
        }
    }
};
static_assert(sizeof(SpinLock424410) == 0x8, "SpinLock424410 size");

class BSFaceGenKeyframe424410
{
public:
    virtual ~BSFaceGenKeyframe424410();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04(bool a_flag);

    std::uint32_t type;   // 08
    float         unk0C;  // 0C
};
static_assert(sizeof(BSFaceGenKeyframe424410) == 0x10, "BSFaceGenKeyframe424410 size");

class BSFaceGenKeyframeMultiple424410 : public BSFaceGenKeyframe424410
{
public:
    bool Function430870(float a_value);  // callee at 0x430870

    float*        values;     // 10
    std::uint32_t count;      // 18
    bool          isUpdated;  // 1C
};
static_assert(sizeof(BSFaceGenKeyframeMultiple424410) == 0x20, "BSFaceGenKeyframeMultiple424410 size");

class BSFaceGenAnimationData : public NiExtraData
{
public:
    void Reset(float a_duration, bool a_resetExpressions, bool a_resetModifiers, bool a_resetCustom, bool a_blink);  // callee at 0x4241d0
    void Function424410(bool a_enable, bool a_instant);  // compared: 0x424410
    void Function4246c0(const float* a_values);          // callee at 0x4246c0
    void Function4249c0();                               // callee at 0x4249c0

    BSFaceGenKeyframeMultiple424410* transitionTargetKeyFrame;  // 018
    BSFaceGenKeyframeMultiple424410  expressionKeyFrame;        // 020
    BSFaceGenKeyframeMultiple424410  unk040;                    // 040
    BSFaceGenKeyframeMultiple424410  modifierKeyFrame;          // 060
    BSFaceGenKeyframeMultiple424410  phenomeKeyFrame;           // 080
    BSFaceGenKeyframeMultiple424410  customKeyFrame;            // 0A0
    BSFaceGenKeyframeMultiple424410  unk0C0;                    // 0C0
    BSFaceGenKeyframeMultiple424410  unk0E0;                    // 0E0
    BSFaceGenKeyframeMultiple424410  unk100;                    // 100
    BSFaceGenKeyframeMultiple424410  unk120;                    // 120
    BSFaceGenKeyframeMultiple424410  unk140;                    // 140
    std::uint8_t                     unk160[0xB5];              // 160
    bool                             unk215;                    // 215
    std::uint8_t                     unk216;                    // 216
    bool                             unk217;                    // 217
    std::uint16_t                    unk218;                    // 218
    bool                             unk21A;                    // 21A
    std::uint8_t                     unk21B[3];                 // 21B
    bool                             exprOverride;              // 21E
    std::uint8_t                     unk21F;                    // 21F
    SpinLock424410                   lock;                      // 220
    EntryHandle424410                unk228;                    // 228
};
static_assert(offsetof(BSFaceGenAnimationData, expressionKeyFrame) == 0x20, "expressionKeyFrame offset");
static_assert(offsetof(BSFaceGenKeyframeMultiple424410, isUpdated) == 0x1C, "isUpdated offset");
static_assert(offsetof(BSFaceGenAnimationData, unk215) == 0x215, "unk215 offset");
static_assert(offsetof(BSFaceGenAnimationData, unk217) == 0x217, "unk217 offset");
static_assert(offsetof(BSFaceGenAnimationData, unk21A) == 0x21A, "unk21A offset");
static_assert(offsetof(BSFaceGenAnimationData, exprOverride) == 0x21E, "exprOverride offset");
static_assert(offsetof(BSFaceGenAnimationData, lock) == 0x220, "lock offset");
static_assert(offsetof(BSFaceGenAnimationData, unk228) == 0x228, "unk228 offset");
static_assert(sizeof(BSFaceGenAnimationData) == 0x230, "BSFaceGenAnimationData size");

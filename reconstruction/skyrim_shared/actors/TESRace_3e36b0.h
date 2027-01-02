// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and layouts as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESRace, TESRace::InitializeData, RACE_DATA, TESModel, BGSTextureModel, BGSBehaviorGraphModel, BSFixedString, BSTArray, BSTSmartPointer, NiPoint3, BaseFormComponent, TESForm, skeletonModels, data, clampFaceGeoValue, clampFaceGeoValue2, bodyTextureModels, behaviorGraphs, defaultVoiceTypes, bodyPartData, decapitateArmors, bloodImpactMaterial, impactDataSet, dismemberBlood, corpseOpenSound, corpseCloseSound, bipedObjectNameA, validEquipTypes, unarmedEquipSlot, morphRace, armorParentRace, baseMoveTypes, faceRelatedData, mountOffset, dismountOffset, mountCameraOffset: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// InitializeDataComponent, ClearDataComponent, CopyComponent: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESRace::InitializeData: CRASHLOGGER_PDB(59818@2026.10.24)
// RefCounted2b0, ReleaseObject, Release, refCount, Part19adc0, unk*, g_float*, g_defaultAngleTolerance20a0e98, g_voiceType*, FreeBuffer: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

class BGSArtObject;
class BGSBodyPartData;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSMovementType;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class TESObjectARMO;

class RefCounted2b0
{
public:
    virtual ~RefCounted2b0();     // 00
    virtual void ReleaseObject(); // 01 (0x08)

    // Atomically decrements the reference count and releases the object when it reaches zero.
    std::uint32_t Release()
    {
        // intrinsic: atomic reference count decrement shared across threads
        std::uint32_t count = static_cast<std::uint32_t>(_InterlockedDecrement(&refCount));
        if (count == 0) {
            ReleaseObject();
        }
        return count;
    }

    // volatile: reference count updated atomically by interlocked instructions across threads
    volatile long refCount;       // 08
};
static_assert(offsetof(RefCounted2b0, refCount) == 0x08, "RefCounted2b0::refCount offset");

template <class T>
class BSTSmartPointer
{
public:
    // Clears the owned pointer and releases the previous target, if any.
    void reset()
    {
        if (object) {
            T* ptr = object;
            object = nullptr;
            ptr->Release();
        }
    }

    T* object;  // 00
};
static_assert(sizeof(BSTSmartPointer<RefCounted2b0>) == 0x8, "BSTSmartPointer size");

class Part19adc0
{
public:
    ~Part19adc0();  // callee at 0x19adc0

    std::uint64_t unk00;  // 00
};
static_assert(sizeof(Part19adc0) == 0x8, "Part19adc0 size");

template <class T>
class BSTArray
{
public:
    void FreeBuffer();  // callee at 0xce0ed0

    // Destroys all elements, frees the backing buffer, and resets the count.
    void clear()
    {
        T* ptr = data;
        if (ptr) {
            std::uint32_t count = size;
            for (std::uint32_t i = 0; i < count; ++i) {
                ptr->~T();
                ++ptr;
            }
            FreeBuffer();
            size = 0;
        }
    }

    T*            data;      // 00
    std::uint32_t capacity;  // 08
    std::uint32_t unk0C;     // 0C
    std::uint32_t size;      // 10
    std::uint32_t unk14;     // 14
};
static_assert(sizeof(BSTArray<Part19adc0>) == 0x18, "BSTArray size");

class BSFixedString
{
public:
    BSFixedString(const char* a_text);                     // callee at 0xeb0f90
    ~BSFixedString();                                      // callee at 0xeb1100
    BSFixedString& operator=(const BSFixedString& a_rhs);  // callee at 0xeb11e0

    const char* data;  // 00
};
static_assert(sizeof(BSFixedString) == 0x8, "BSFixedString size");

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                         // 00
    virtual void InitializeDataComponent();               // 01 (0x08)
    virtual void ClearDataComponent();                    // 02 (0x10)
    virtual void CopyComponent(BaseFormComponent* a_rhs); // 03 (0x18)
};

class TESModel : public BaseFormComponent
{
public:
    std::uint8_t unk08[0x20];  // 08
};
static_assert(sizeof(TESModel) == 0x28, "TESModel size");

class BGSTextureModel : public TESModel
{
};
static_assert(sizeof(BGSTextureModel) == 0x28, "BGSTextureModel size");

class BGSBehaviorGraphModel : public TESModel
{
};
static_assert(sizeof(BGSBehaviorGraphModel) == 0x28, "BGSBehaviorGraphModel size");

struct NiPoint3
{
    float x;  // 0
    float y;  // 4
    float z;  // 8
};
static_assert(sizeof(NiPoint3) == 0xC, "NiPoint3 size");

struct SkillBoost
{
    std::int8_t  skill;  // 0
    std::uint8_t bonus;  // 1
};
static_assert(sizeof(SkillBoost) == 0x2, "SkillBoost size");

struct RACE_DATA
{
    SkillBoost    skillBoosts[7];     // 00 (E8)
    std::uint16_t unk0E;              // 0E (F6)
    float         height[2];          // 10 (F8)
    float         weight[2];          // 18 (100)
    std::uint32_t flags;              // 20 (108)
    float         startingHealth;     // 24 (10C)
    float         startingMagicka;    // 28 (110)
    float         startingStamina;    // 2C (114)
    float         baseCarryWeight;    // 30 (118)
    float         baseMass;           // 34 (11C)
    float         accelerate;         // 38 (120)
    float         decelerate;         // 3C (124)
    std::uint32_t size;               // 40 (128)
    std::int32_t  headBipedObject;    // 44 (12C)
    std::int32_t  hairBipedObject;    // 48 (130)
    float         injuredHealthPct;   // 4C (134)
    std::int32_t  shieldBipedObject;  // 50 (138)
    float         healthRegen;        // 54 (13C)
    float         magickaRegen;       // 58 (140)
    float         staminaRegen;       // 5C (144)
    float         unarmedDamage;      // 60 (148)
    float         unarmedReach;       // 64 (14C)
    std::int32_t  bodyBipedObject;    // 68 (150)
    float         aimAngleTolerance;  // 6C (154)
    float         flightRadius;       // 70 (158)
    float         angleAcceleration;  // 74 (15C)
    float         angleTolerance;     // 78 (160)
    std::uint32_t unk7C;              // 7C (164)
    NiPoint3      mountOffset;        // 80 (168)
    NiPoint3      dismountOffset;     // 8C (174)
    NiPoint3      mountCameraOffset;  // 98 (180)
};
static_assert(sizeof(RACE_DATA) == 0xA4, "RACE_DATA size");

class TESForm : public BaseFormComponent
{
public:
    std::uint8_t unk08[0x18];  // 08
};
static_assert(sizeof(TESForm) == 0x20, "TESForm size");

class TESRace : public TESForm
{
public:
    struct FaceRelatedData;

    virtual ~TESRace();              // 00
    virtual void InitializeData();   // compared: 0x3e36b0

    std::uint8_t                   unk20[0x78];           // 020
    TESModel                       skeletonModels[2];     // 098
    RACE_DATA                      data;                  // 0E8
    float                          clampFaceGeoValue;     // 18C
    float                          clampFaceGeoValue2;    // 190
    std::uint32_t                  unk194;                // 194
    BGSTextureModel                bodyTextureModels[2];  // 198
    BGSBehaviorGraphModel          behaviorGraphs[2];     // 1E8
    std::uint8_t                   unk238[0x20];          // 238
    BGSVoiceType*                  defaultVoiceTypes[2];  // 258
    BGSBodyPartData*               bodyPartData;          // 268
    TESObjectARMO*                 decapitateArmors[2];   // 270
    BSTArray<Part19adc0>           unk280[2];             // 280
    BSTSmartPointer<RefCounted2b0> unk2B0[4];             // 2B0
    std::uint8_t                   unk2D0[0x18];          // 2D0
    BGSMaterialType*               bloodImpactMaterial;   // 2E8
    BGSImpactDataSet*              impactDataSet;         // 2F0
    BGSArtObject*                  dismemberBlood;        // 2F8
    BGSSoundDescriptorForm*        corpseOpenSound;       // 300
    BGSSoundDescriptorForm*        corpseCloseSound;      // 308
    BSFixedString                  bipedObjectNameA[32];  // 310
    std::uint8_t                   unk410[0x18];          // 410
    std::uint32_t                  validEquipTypes;       // 428
    std::uint32_t                  unk42C;                // 42C
    BGSEquipSlot*                  unarmedEquipSlot;      // 430
    TESRace*                       morphRace;             // 438
    TESRace*                       armorParentRace;       // 440
    std::uint8_t                   unk448[0x30];          // 448
    BGSMovementType*               baseMoveTypes[6];      // 478
    FaceRelatedData*               faceRelatedData[2];    // 4A8
};
static_assert(offsetof(TESRace, skeletonModels) == 0x98, "skeletonModels offset");
static_assert(offsetof(TESRace, data) == 0xE8, "data offset");
static_assert(offsetof(TESRace, bodyTextureModels) == 0x198, "bodyTextureModels offset");
static_assert(offsetof(TESRace, behaviorGraphs) == 0x1E8, "behaviorGraphs offset");
static_assert(offsetof(TESRace, defaultVoiceTypes) == 0x258, "defaultVoiceTypes offset");
static_assert(offsetof(TESRace, unk280) == 0x280, "unk280 offset");
static_assert(offsetof(TESRace, unk2B0) == 0x2B0, "unk2B0 offset");
static_assert(offsetof(TESRace, bipedObjectNameA) == 0x310, "bipedObjectNameA offset");
static_assert(offsetof(TESRace, validEquipTypes) == 0x428, "validEquipTypes offset");
static_assert(offsetof(TESRace, baseMoveTypes) == 0x478, "baseMoveTypes offset");
static_assert(offsetof(TESRace, faceRelatedData) == 0x4A8, "faceRelatedData offset");
static_assert(sizeof(TESRace) == 0x4B8, "TESRace size");

extern float          g_float209ccf0;      // data at 0x209ccf0
extern float          g_float209cd08;      // data at 0x209cd08
extern float          g_float209cd20;      // data at 0x209cd20
extern float          g_float209cd38;      // data at 0x209cd38
extern float          g_float20a5c18;      // data at 0x20a5c18
extern float          g_defaultAngleTolerance20a0e98;  // data at 0x20a0e98, in degrees
extern BGSVoiceType*  g_voiceType31e0400;  // data at 0x31e0400
extern BGSVoiceType*  g_voiceType31e0408;  // data at 0x31e0408

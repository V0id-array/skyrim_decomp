// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x3e36b0 TESRace::InitializeData
// Adapted bodies: none
#include "TESRace_3e36b0.h"

#include <cstring>

// Resets race stats, model components, default voices, biped names, and owned arrays/pointers.
void TESRace::InitializeData()
{
    std::memset(&data, 0, sizeof(data));
    for (int i = 0; i < 7; ++i) {
        data.skillBoosts[i].skill = -1;
    }

    data.weight[0] = 1.0f;
    data.height[0] = 1.0f;
    data.weight[1] = 1.0f;
    data.height[1] = 1.0f;

    data.startingHealth = g_float209ccf0;
    data.healthRegen = 0.0f;
    data.startingMagicka = g_float209cd08;
    data.magickaRegen = 0.0f;
    data.startingStamina = g_float209cd20;
    data.staminaRegen = 0.0f;

    data.baseMass = g_float209cd38;
    data.accelerate = 1.0f;
    data.decelerate = 1.0f;
    data.size = 1;
    data.headBipedObject = -1;
    data.hairBipedObject = -1;
    data.shieldBipedObject = -1;
    data.bodyBipedObject = -1;
    data.unarmedDamage = 0.0f;
    data.unarmedReach = g_float20a5c18;
    data.aimAngleTolerance = 0.0f;
    data.flightRadius = 0.0f;
    data.angleAcceleration = 0.25f;
    // NOTE: assigned twice in the original initialization sequence.
    data.angleTolerance = g_defaultAngleTolerance20a0e98;
    data.angleTolerance = g_defaultAngleTolerance20a0e98;
    data.unk7C = 0;

    data.mountOffset.x = -63.479f;
    data.mountOffset.y = 0.0f;
    data.mountOffset.z = 0.0f;
    data.dismountOffset.x = -50.0f;
    data.dismountOffset.y = 0.0f;
    data.dismountOffset.z = 65.0f;
    data.mountCameraOffset.x = 0.0f;
    data.mountCameraOffset.y = -300.0f;
    data.mountCameraOffset.z = 0.0f;

    defaultVoiceTypes[0] = g_voiceType31e0400;
    defaultVoiceTypes[1] = g_voiceType31e0408;
    decapitateArmors[0] = nullptr;
    decapitateArmors[1] = nullptr;
    clampFaceGeoValue = 0.0f;
    clampFaceGeoValue2 = 0.0f;
    validEquipTypes = 0xFFFFEFFF;
    bodyPartData = nullptr;
    morphRace = nullptr;
    armorParentRace = nullptr;

    for (int i = 0; i < 2; ++i) {
        skeletonModels[i].InitializeDataComponent();
        behaviorGraphs[i].InitializeDataComponent();
    }

    bloodImpactMaterial = nullptr;
    impactDataSet = nullptr;
    dismemberBlood = nullptr;
    corpseOpenSound = nullptr;
    corpseCloseSound = nullptr;
    unarmedEquipSlot = nullptr;

    for (int i = 0; i < 32; ++i) {
        // literal: OBSERVED; empty string
        static const BSFixedString kEmpty("");
        bipedObjectNameA[i] = kEmpty;
    }

    std::memset(baseMoveTypes, 0, sizeof(baseMoveTypes));

    unk280[0].clear();
    unk280[1].clear();
    unk2B0[0].reset();
    unk2B0[1].reset();
    unk2B0[2].reset();
    unk2B0[3].reset();
    faceRelatedData[0] = nullptr;
    faceRelatedData[1] = nullptr;
}

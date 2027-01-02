// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-noeh-root-includes.json
// 0x424410 BSFaceGenAnimationData::Function424410
// Adapted bodies: none.
#include "BSFaceGenAnimationData_424410.h"

// Enables facegen animation state via Reset, or disables it by clearing keyframes under the lock.
void BSFaceGenAnimationData::Function424410(bool a_enable, bool a_instant)
{
    if (a_enable) {
        if (unk21A) {
            return;
        }
        Reset(a_instant ? 0.0f : 1.0f, true, true, false, true);
        unk21A = a_enable;
        unk217 = true;
        return;
    }

    if (!unk21A) {
        return;
    }

    unk21A = false;
    const float duration = a_instant ? 0.0f : 1.0f;

    lock.Lock(0);

    Function4249c0();

    expressionKeyFrame.Function430870(0.0f);
    if (duration > 0.0f) {
        // The last two values, for combat, are omitted and zero-initialized by the language (15 explicit elements: 7 dialogue + 8 mood).
        float values[kExpressionCount] = {
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,        // dialogue
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,  // mood
        };
        if (!exprOverride) {
            Function4246c0(values);
        }
    } else if (!expressionKeyFrame.isUpdated) {
        expressionKeyFrame.Unk_04(true);
    }

    unk0E0.Function430870(0.0f);
    if (duration <= 0.0f) {
        unk0E0.Unk_04(true);
    }

    unk120.Function430870(0.0f);
    if (duration <= 0.0f) {
        unk120.Unk_04(true);
    }

    unk228 = EntryHandle424410(nullptr);

    unk040.Function430870(0.0f);
    if (duration <= 0.0f) {
        unk040.Unk_04(true);
    }

    modifierKeyFrame.Function430870(0.0f);
    if (duration <= 0.0f) {
        modifierKeyFrame.Unk_04(true);
    }

    phenomeKeyFrame.Function430870(0.0f);
    if (duration <= 0.0f) {
        phenomeKeyFrame.Unk_04(true);
    }

    if (duration == 0.0f) {
        unk0C0.Unk_04(true);
        unk100.Unk_04(true);
        unk140.Unk_04(true);
    }

    lock.Unlock();

    unk215 = true;
    unk217 = true;
}

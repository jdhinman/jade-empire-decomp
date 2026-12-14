// Function: je_game_00681990
// Address:  0x00681990 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:12:02.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681990
/*
 * Notes:
 * CObjectVisualState::GetTintAndAlpha(Vector3& vOutTint, float& fOutAlpha) const is a 50-byte __thiscall render-state query (callee cleans 2 stack arguments via ret 0x8) in BioWare_GameLogic.cpp, called from 0x00409300.
 * 
 * Parameters & Object Layout (ECX = this):
 * - +0x314: m_bHasAlphaOverride (1-byte boolean flag; also exposed by the sibling getter at 0x00681980).
 * - +0x320: m_fAlphaOverride (32-bit IEEE 754 float opacity value used when m_bHasAlphaOverride is non-zero).
 * - vOutTint ([esp+0x4]): output Vector3 reference receiving the RGB tint multiplier.
 * - fOutAlpha ([esp+0x8]): output float reference receiving the alpha multiplier.
 * 
 * Algorithm & Side Effects:
 * Unconditionally writes white tint (1.0f, 1.0f, 1.0f) into vOutTint. If m_bHasAlphaOverride (+0x314) is non-zero, copies m_fAlphaOverride (+0x320) into fOutAlpha; otherwise writes 1.0f (fully opaque).
 * 
 * Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), the IEEE 754 constant 1.0f (0x3f800000) is materialized once into EDX and reused as an integer immediate store for all three components of vOutTint and for the false-branch store to fOutAlpha, avoiding any x87 FPU instructions and emitting duplicated ret 0x8 epilogues with zero stack frame.
 */

#include "je_common.h"

class CObjectVisualState {
public:
    unsigned char m_pad00[0x314];
    bool m_bHasAlphaOverride;
    unsigned char m_pad315[0xb];
    float m_fAlphaOverride;

    void GetTintAndAlpha(Vector3& vOutTint, float& fOutAlpha) const;
};

void CObjectVisualState::GetTintAndAlpha(Vector3& vOutTint, float& fOutAlpha) const {
    vOutTint.x = 1.0f;
    vOutTint.y = 1.0f;
    vOutTint.z = 1.0f;
    if (m_bHasAlphaOverride) {
        fOutAlpha = m_fAlphaOverride;
    } else {
        fOutAlpha = 1.0f;
    }
}

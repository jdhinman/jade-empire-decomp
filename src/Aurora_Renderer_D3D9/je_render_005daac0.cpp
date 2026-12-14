// Function: je_render_005daac0
// Address:  0x005daac0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:21:32.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005daac0
/*
 * Notes:
 * CAurTextureRef::SetTextureByName is a texture/resource binding setter in Aurora_Renderer_D3D9.cpp that resolves a named texture through the global Aurora texture manager and invalidates cached per-reference state whenever the bound handle changes.
 * 
 * Parameters and layout: uses __thiscall with the CAurTextureRef pointer in ECX and const char* szTextureName at [esp+0x4]. It accesses the global manager pointer g_pAurTextureManager (0x75ecf4) and invokes FindOrLoadTexture (0x00647890, which returns -1 on a null name pointer or a valid 32-bit texture handle otherwise). Within CAurTextureRef, offset +0x1C stores int32_t m_nTextureHandle, +0x34 stores m_nCachedState, and +0x40 stores m_nFrameStamp.
 * 
 * Algorithm and invariants: queries g_pAurTextureManager->FindOrLoadTexture(szTextureName) and compares the returned handle against m_nTextureHandle. If identical, the method returns immediately without touching cached state. If different (including transitions to or from -1), it stores the new handle at +0x1C and zeroes both +0x34 and +0x40.
 * 
 * Codegen: compiled as a 39-byte __thiscall (ret 0x4) saving only ESI for the this pointer across the manager call. MSVC 7.1 reloads EAX via XOR EAX, EAX after the handle store to clear both +0x34 and +0x40 with compact register-to-memory MOV instructions.
 */

#include "je_common.h"

class CAurTextureManager {
public:
    int32_t FindOrLoadTexture(const char* szTextureName);
};

extern CAurTextureManager* g_pAurTextureManager;

class CAurTextureRef {
public:
    uint8_t m_pad00[0x1C];
    int32_t m_nTextureHandle;
    uint8_t m_pad20[0x14];
    int32_t m_nCachedState;
    uint8_t m_pad38[0x08];
    int32_t m_nFrameStamp;

    void SetTextureByName(const char* szTextureName);
};

void CAurTextureRef::SetTextureByName(const char* szTextureName) {
    int32_t nHandle = g_pAurTextureManager->FindOrLoadTexture(szTextureName);
    if (m_nTextureHandle != nHandle) {
        m_nTextureHandle = nHandle;
        m_nCachedState = 0;
        m_nFrameStamp = 0;
    }
}

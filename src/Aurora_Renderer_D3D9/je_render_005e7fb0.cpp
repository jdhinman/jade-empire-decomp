// Function: je_render_005e7fb0
// Address:  0x005e7fb0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:49:58.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7fb0
/*
 * Notes:
 * Role & Subsystem:
 * CAurMaterialWrapper::SetTexture replaces the texture resource bound to an Aurora renderer material/node data block (Aurora_Renderer_D3D9.cpp). It safely releases any previously held texture handle before loading and binding the new texture by name.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CAurMaterialWrapper* containing m_pData (CAurMaterialData*, offset 0x04).
 * - CAurMaterialData: holds m_pTexture (CAurTexture*, offset 0x2c), the reference-counted renderer texture object.
 * - szTextureName (const char*, stack arg 1 at [esp+0x8] after push esi, callee-cleaned via ret 0x4): texture name or resource identifier passed to AurLoadTexture.
 * 
 * Algorithm & Side Effects:
 * 1. Reads this->m_pData->m_pTexture.
 * 2. If non-null, calls the __cdecl renderer helper AurReleaseTexture(m_pData->m_pTexture) (at 0x599690) to decrement its reference count / release GPU resources, then sets m_pData->m_pTexture to NULL.
 * 3. Calls the __cdecl renderer helper AurLoadTexture(szTextureName) (at 0x59cd00) and stores the returned CAurTexture* into this->m_pData->m_pTexture.
 * 
 * Edge Cases & Invariants:
 * Assumes this->m_pData is non-null. Clearing m_pData->m_pTexture to NULL immediately after AurReleaseTexture ensures no dangling pointer remains visible during AurLoadTexture (even if loading fails and returns NULL or triggers callbacks).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall saves this in ESI and reloads this->m_pData into ECX after each __cdecl call (since external calls may alias memory), cleaning 4 bytes per call with add esp, 4 before pop esi; ret 0x4.
 */

#include "je_common.h"

struct CAurTexture;

struct CAurMaterialData {
    uint8_t m_pad00[0x2c];
    CAurTexture* m_pTexture;
};

extern "C" {
    void AurReleaseTexture(CAurTexture* pTexture);
    CAurTexture* AurLoadTexture(const char* szTextureName);
}

class CAurMaterialWrapper {
public:
    uint8_t m_pad00[0x4];
    CAurMaterialData* m_pData;

    void SetTexture(const char* szTextureName);
};

void CAurMaterialWrapper::SetTexture(const char* szTextureName) {
    if (m_pData->m_pTexture != 0) {
        AurReleaseTexture(m_pData->m_pTexture);
        m_pData->m_pTexture = 0;
    }
    m_pData->m_pTexture = AurLoadTexture(szTextureName);
}

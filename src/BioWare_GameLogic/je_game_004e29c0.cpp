// Function: je_game_004e29c0
// Address:  0x004e29c0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:46:17.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e29c0
/*
 * Notes:
 * CSoundEmitter::SetSoundResRef(const CExoResRef& cResRef) is a __thiscall member function in BioWare_GameLogic.cpp (VA 0x004e29c0, 70 B) that updates a sound object's attached resource handle to match a requested CResRef, avoiding redundant release/reload when the same resource is already bound.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): sound object / emitter instance.
 * - cResRef (stack arg +0x4, ret 0x4 -> EDI): const reference to the target 16-byte CResRef.
 * - this +0x34 (ESI = &this->m_pSoundHandle): CSoundResourceHandle* m_pSoundHandle, a pointer to a resource handle whose first dword (+0x00) points to CSoundResourceData*.
 * - CSoundResourceData +0x10: CExoResRef m_cResRef, compared via CExoResRef::operator== (0x00653860).
 * - g_pSoundResourceManager (0x0076c92c): global resource/sound manager providing ReleaseSound(CSoundResourceHandle**) (0x00678250) and AcquireSound(const CExoResRef&, CSoundResourceHandle**) (0x00678620).
 * 
 * Behavior & Edge Cases:
 * 1. If m_pSoundHandle != NULL, m_pSoundHandle->m_pData != NULL, and m_pSoundHandle->m_pData->m_cResRef == cResRef, returns immediately without touching the resource manager.
 * 2. Otherwise, if m_pSoundHandle != NULL, releases the old handle via g_pSoundResourceManager->ReleaseSound(&m_pSoundHandle).
 * 3. Acquires the requested resource into &m_pSoundHandle via g_pSoundResourceManager->AcquireSound(cResRef, &m_pSoundHandle).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy) caches &this->m_pSoundHandle in ESI and cResRef in EDI, tests m_pSoundHandle and m_pData before calling CResRef::operator==, then re-checks [esi] before calling ReleaseSound and AcquireSound.
 */

#include "je_common.h"

struct CExoResRef {
    char m_resRef[16];
    int operator==(const CExoResRef& other) const;
};

struct CSoundResourceData {
    uint8_t m_pad00[0x10];
    CExoResRef m_cResRef;
};

struct CSoundResourceHandle {
    CSoundResourceData* m_pData;
};

class CSoundResourceManager {
public:
    void ReleaseSound(CSoundResourceHandle** ppHandle);
    void AcquireSound(const CExoResRef& cResRef, CSoundResourceHandle** ppHandle);
};

extern CSoundResourceManager* g_pSoundResourceManager;

class CSoundEmitter {
public:
    uint8_t m_pad00[0x34];
    CSoundResourceHandle* m_pSoundHandle;

    void SetSoundResRef(const CExoResRef& cResRef);
};

void CSoundEmitter::SetSoundResRef(const CExoResRef& cResRef) {
    if (m_pSoundHandle != 0 && m_pSoundHandle->m_pData != 0 &&
        m_pSoundHandle->m_pData->m_cResRef == cResRef) {
        return;
    }
    if (m_pSoundHandle != 0) {
        g_pSoundResourceManager->ReleaseSound(&m_pSoundHandle);
    }
    g_pSoundResourceManager->AcquireSound(cResRef, &m_pSoundHandle);
}

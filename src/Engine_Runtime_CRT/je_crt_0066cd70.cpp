// Function: je_crt_0066cd70
// Address:  0x0066cd70 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:02:11.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066cd70
/*
 * Notes:
 * CSoundManager::Play3DSound(int32_t nArg1, const CExoStringEx* psName, Vector3 vPos, int32_t nArg6) plays a 3D positional sound effect in the Aurora Engine audio subsystem, with automatic 2D fallback when 3D audio is disabled.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CSoundManager* instance, forwarded directly to Play2DSound (0x0066cb10) on the 2D fallback path.
 * - nArg1 ([esp+0x1c]): sound/source identifier or channel category forwarded to Play2DSound / CSoundInstance::Play.
 * - psName ([esp+0x20]): pointer to CExoString (m_sString at +0x00); must be non-null and non-empty.
 * - vPos ([esp+0x24..+0x2c]): 12-byte Vector3 world position passed by value to CSoundInstance::SetPosition (0x00676960).
 * - nArg6 ([esp+0x30]): sound flags/priority parameter.
 * - g_pApp->m_pGameWorld (+0xa0) -> m_bDisable3DAudio (+0x120): non-zero forces 2D playback via Play2DSound(nArg1, psName, nArg6, 0, 0).
 * - CSoundInstance (0x30 bytes, ctor 0x006767a0, virtual dtor at vtable +0x14): m_nChannelHandle at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns 0 if psName->m_sString is null or empty (first byte == 0).
 * 2. If g_pApp->m_pGameWorld->m_bDisable3DAudio != 0, delegates immediately to Play2DSound(nArg1, psName, nArg6, 0, 0) and returns its result.
 * 3. Allocates a 0x30-byte CSoundInstance via operator new (0x006b27aa) under an SEH try-state 0 guard and constructs it (0x006767a0); returns 0 if allocation fails.
 * 4. Copies vPos by value to CSoundInstance::SetPosition (0x00676960) and calls CSoundInstance::Play(nArg1, psName, nArg6, -1.0f, 0) (0x00676f70).
 * 5. If pSound->m_nChannelHandle (+0x08) is 0, calls psName->CStr() (0x00653f10, likely residual debug logging) and deletes pSound via virtual deleting destructor (vtable +0x14, flag 1).
 * 6. If Play returned 0, calls psName->CStr() again, then returns bPlayed.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc) uses an SEH frame solely for the exception-safe new CSoundInstance() expression (reusing psName's stack slot [esp+0x20] for the raw allocation pointer). Splitting the null and empty-string checks places the shared return-0 epilogue inline at L50 after the pSound null check, and caching g_pApp->m_pGameWorld in a local pointer aligns the scratch register phase (eax/ecx/edx) across the entire function.
 */

#include "je_common.h"

class CExoStringEx {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    const char* CStr() const;
};

class CGameWorld {
public:
    unsigned char m_pad00[0x120];
    int32_t m_bDisable3DAudio;
};

class CGameApp {
public:
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pGameWorld;
};

extern CGameApp* g_pApp;

class CSoundInstance {
public:
    uint32_t m_nField04;
    int32_t m_nChannelHandle; // +0x08
    unsigned char m_pad0c[0x24];

    CSoundInstance();
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual ~CSoundInstance(); // +0x14

    void SetPosition(Vector3 vPos);
    int32_t Play(int32_t nArg1, const CExoStringEx* psName, int32_t nArg6, float fVolume, int32_t nFlags);
};

class CSoundManager {
public:
    int32_t Play2DSound(int32_t nArg1, const CExoStringEx* psName, int32_t nArg6, int32_t nZero1, int32_t nZero2);
    int32_t Play3DSound(int32_t nArg1, const CExoStringEx* psName, Vector3 vPos, int32_t nArg6);
};

int32_t CSoundManager::Play3DSound(int32_t nArg1, const CExoStringEx* psName, Vector3 vPos, int32_t nArg6) {
    if (psName->m_sString == 0) {
        return 0;
    }
    if (psName->m_sString[0] == '\0') {
        return 0;
    }

    CGameWorld* pWorld = g_pApp->m_pGameWorld;
    if (pWorld->m_bDisable3DAudio != 0) {
        return Play2DSound(nArg1, psName, nArg6, 0, 0);
    }

    CSoundInstance* pSound = new CSoundInstance();
    if (pSound == 0) {
        return 0;
    }

    pSound->SetPosition(vPos);
    int32_t bPlayed = pSound->Play(nArg1, psName, nArg6, -1.0f, 0);
    if (pSound->m_nChannelHandle == 0) {
        psName->CStr();
        delete pSound;
    }
    if (bPlayed == 0) {
        psName->CStr();
    }
    return bPlayed;
}

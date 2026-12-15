// Function: je_audio_00676190
// Address:  0x00676190 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:07:21.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676190
/*
 * Notes:
 * CSoundObject::LoadAudioStream loads or reloads a primary or secondary Vorbis/PCM audio stream for an in-world sound object in the Aurora audio subsystem, managing old buffer/stream lifetimes and validating the owning game object.
 * 
 * Parameters & Key Offsets:
 * - this (CSoundObject*, ECX): m_oidOwner (uint32_t) at +0x2C, m_sSoundName (12-byte CExoStr) at +0x30, m_nSoundFlags (uint32_t) at +0x3C, m_pPrimaryBuffer at +0x48, m_pPrimaryStream at +0x4C, m_pSecondaryBuffer at +0x50, m_pSecondaryStream at +0x54, m_bHasSecondary (int32_t) at +0x58.
 * - bUseSecondary (int32_t): non-zero loads into the secondary slot (marking m_bHasSecondary = 1); zero loads into the primary slot.
 * 
 * Algorithm & Side Effects:
 * 1. Copies m_sSoundName into a local 12-byte CExoStr (EH state 0, dtor 0x5A1A50).
 * 2. If bUseSecondary != 0: deletes existing m_pSecondaryBuffer and m_pSecondaryStream (via virtual deleting dtor slot 0), sets m_bHasSecondary = 1, and returns g_pSoundManager->LoadStream(&sSoundName, m_nSoundFlags, &m_pSecondaryBuffer, &m_pSecondaryStream) (0x66A3E0).
 * 3. Otherwise: deletes existing m_pPrimaryBuffer and m_pPrimaryStream, verifies m_sSoundName.GetLength() != 0 (0x6540A0), resolves m_oidOwner via g_pAppManager->GetServerExoApp()->GetGameObject(GetOwnerId()) (0x4611B0), and checks pObj->AsSoundSource() (vtable +0x18). Returns 0 early if any check fails.
 * 4. Loads the primary stream via g_pSoundManager->LoadStream; if m_bHasSecondary != 0, frees both secondary pointers and resets m_bHasSecondary = 0. Returns the LoadStream result.
 * 
 * Compiler Codegen Notes:
 * - Passing GetOwnerId() prvalue to const uint32_t& causes MSVC 7.1 to coalesce the temporary into the dead bUseSecondary parameter slot ([esp+0x2C]) with sub esp, 0xC.
 * - Inline GetServerExoApp() aligns edx/eax for the global load and address push, and assigning pObj->AsSoundSource() to a local pointer emits cmp eax, ebp for a 141/141 match.
 */

#include "je_common.h"

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nHash;

    CExoStr(const CExoStr& sOther);
    ~CExoStr();
    int32_t GetLength() const;
};

class CAudioBuffer {
public:
    virtual ~CAudioBuffer();
};

class CAudioStream {
public:
    virtual ~CAudioStream();
};

class CSoundManager {
public:
    int32_t LoadStream(
        CExoStr* pSoundName,
        uint32_t nFlags,
        CAudioBuffer** ppOutBuffer,
        CAudioStream** ppOutStream
    );
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void* AsSoundSource();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;
extern CSoundManager* g_pSoundManager;

class CSoundObject {
public:
    unsigned char m_pad00[0x2c];
    uint32_t m_oidOwner;
    CExoStr m_sSoundName;
    uint32_t m_nSoundFlags;
    unsigned char m_pad40[0x8];
    CAudioBuffer* m_pPrimaryBuffer;
    CAudioStream* m_pPrimaryStream;
    CAudioBuffer* m_pSecondaryBuffer;
    CAudioStream* m_pSecondaryStream;
    int32_t m_bHasSecondary;

    uint32_t GetOwnerId() const { return m_oidOwner; }
    int32_t LoadAudioStream(int32_t bUseSecondary);
};

int32_t CSoundObject::LoadAudioStream(int32_t bUseSecondary) {
    CExoStr sSoundName(m_sSoundName);

    if (bUseSecondary != 0) {
        if (m_pSecondaryBuffer != 0) {
            delete m_pSecondaryBuffer;
            m_pSecondaryBuffer = 0;
        }
        if (m_pSecondaryStream != 0) {
            delete m_pSecondaryStream;
            m_pSecondaryStream = 0;
        }
        m_bHasSecondary = 1;
        return g_pSoundManager->LoadStream(
            &sSoundName,
            m_nSoundFlags,
            &m_pSecondaryBuffer,
            &m_pSecondaryStream
        );
    }

    if (m_pPrimaryBuffer != 0) {
        delete m_pPrimaryBuffer;
        m_pPrimaryBuffer = 0;
    }
    if (m_pPrimaryStream != 0) {
        delete m_pPrimaryStream;
        m_pPrimaryStream = 0;
    }

    if (m_sSoundName.GetLength() == 0) {
        return 0;
    }

    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(GetOwnerId());
    if (pObj == 0) {
        return 0;
    }
    void* pSrc = pObj->AsSoundSource();
    if (pSrc == 0) {
        return 0;
    }

    int32_t bResult = g_pSoundManager->LoadStream(
        &sSoundName,
        m_nSoundFlags,
        &m_pPrimaryBuffer,
        &m_pPrimaryStream
    );

    if (m_bHasSecondary != 0) {
        if (m_pSecondaryBuffer != 0) {
            delete m_pSecondaryBuffer;
            m_pSecondaryBuffer = 0;
        }
        if (m_pSecondaryStream != 0) {
            delete m_pSecondaryStream;
            m_pSecondaryStream = 0;
        }
        m_bHasSecondary = 0;
    }

    return bResult;
}

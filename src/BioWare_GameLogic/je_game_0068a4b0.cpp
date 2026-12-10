// Function: je_game_0068a4b0
// Address:  0x0068a4b0 (284 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:19:49.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a4b0
/*
 * Notes:
 * `CVisualEffectInstance::LoadVisualEffect` (at `0x0068a4b0`, 284 bytes) initializes a runtime visual-effect instance from an entry in the global VFX rules table (`g_pVfxRulesTable` at `0x008885d4`), configures its render node, and optionally starts a looping 3D sound at the effect's world position.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CVisualEffectInstance*`):
 *   - `+0x10`: `CRenderNode* m_pRenderNode` — scene render node whose virtual slot 82 (`+0x148`) sets an effect parameter.
 *   - `+0xd4`, `+0xd8`, `+0xdc`, `+0xe0`: Runtime timing/state fields (`m_nFieldD4 = nArg4`, `m_nFieldE0 = nArg5`, `m_bFieldDC = 0`, `m_nFieldD8 = 0`).
 *   - `+0xe4`: `CVfxEntry* m_pVfxEntry` — cached pointer into `g_pVfxRulesTable->m_pVfxEntries` (`+0x20dc4`, `sizeof(CVfxEntry) = 0x54`).
 *   - `+0xf0`: `uint32_t m_nFieldF0` — cleared to `0` on entry.
 *   - `+0xf4`: `CSoundHandle m_soundHandle` — embedded 3D sound handle configured via `SetLooping(1)` (`0x00676460`) and played via `g_pAudioSystem->Play3DSound` (`0x0076c92c`, `0x0066cd70`).
 * - `nVfxId` (`int32_t`), `nArg2..nArg5` (`uint32_t`): VFX table row index and spawn/attachment parameters.
 * 
 * ### Algorithm & Side Effects
 * 1. Resets `m_nFieldF0 = 0` and indexes `m_pVfxEntry = &g_pVfxRulesTable->m_pVfxEntries[nVfxId]`.
 * 2. Evaluates `bInfinite = m_pVfxEntry->m_nDurationFlag < 0` and invokes `InitializeModel(m_sModelName.CStr(), nArg2, nArg3, m_nField0C, m_nField10, bInfinite, m_nField50)` (`0x00686340`). Returns `0` on failure.
 * 3. Initializes runtime fields (`m_nFieldD4`, `m_nFieldE0`, `m_bFieldDC`, `m_nFieldD8`) and calls virtual `m_pRenderNode->SetEffectParameter(m_pVfxEntry->m_nField40, 1)`.
 * 4. If `m_pVfxEntry->m_sSoundName != ""` (`0x006539e0`), enables looping on `m_soundHandle`, queries `GetWorldPosition()` (`0x00685c00`), and calls `g_pAudioSystem->Play3DSound(&m_soundHandle, &m_pVfxEntry->m_sSoundName, vPos, -1)`. Returns `1`.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` strength-reduces the `0x54`-byte (84-byte) array stride into `((nVfxId * 8 - nVfxId) * 3) * 4`, keeps `bInfinite` in `eax` (`xor eax, eax; cmp; setl al`) ahead of loading `m_nField50` into `edx`, and places the `return 0` failure path at the function tail after `return 1`.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
    int32_t operator!=(const char* szOther) const;
};

struct CVfxEntry {
    CAuroraString m_sModelName;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint8_t m_pad14[0x1C];
    int32_t m_nDurationFlag;
    uint8_t m_pad34[0x0C];
    uint32_t m_nField40;
    CAuroraString m_sSoundName;
    uint32_t m_nField4C;
    uint32_t m_nField50;
};

class CVfxRulesTable {
public:
    uint8_t m_pad00[0x20DC4];
    CVfxEntry* m_pVfxEntries;
};

extern CVfxRulesTable* g_pVfxRulesTable;

class CRenderNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {} virtual void V37() {}
    virtual void V38() {} virtual void V39() {} virtual void V3A() {} virtual void V3B() {}
    virtual void V3C() {} virtual void V3D() {} virtual void V3E() {} virtual void V3F() {}
    virtual void V40() {} virtual void V41() {} virtual void V42() {} virtual void V43() {}
    virtual void V44() {} virtual void V45() {} virtual void V46() {} virtual void V47() {}
    virtual void V48() {} virtual void V49() {} virtual void V4A() {} virtual void V4B() {}
    virtual void V4C() {} virtual void V4D() {} virtual void V4E() {} virtual void V4F() {}
    virtual void V50() {} virtual void V51() {}
    virtual void SetEffectParameter(uint32_t nValue, int32_t nFlag) {}
};

class CSoundHandle {
public:
    uint8_t m_pad00[0x10];
    void SetLooping(int32_t bLoop);
};

class CAudioSystem {
public:
    void Play3DSound(CSoundHandle* pSound, const CAuroraString* pSoundName, CFloatVec3 vPos, int32_t nPriority);
};

extern CAudioSystem* g_pAudioSystem;

class CVisualEffectInstance {
public:
    uint8_t m_pad00[0x10];
    CRenderNode* m_pRenderNode;
    uint8_t m_pad14[0xC0];
    uint32_t m_nFieldD4;
    uint32_t m_nFieldD8;
    uint8_t m_bFieldDC;
    uint8_t m_padDD[3];
    uint32_t m_nFieldE0;
    CVfxEntry* m_pVfxEntry;
    uint8_t m_padE8[0x08];
    uint32_t m_nFieldF0;
    CSoundHandle m_soundHandle;

    int32_t InitializeModel(const char* szModel, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4, uint32_t nArg5, int32_t bInfinite, uint32_t nArg7);
    CFloatVec3 GetWorldPosition();
    int32_t LoadVisualEffect(int32_t nVfxId, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4, uint32_t nArg5);
};

int32_t CVisualEffectInstance::LoadVisualEffect(int32_t nVfxId, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4, uint32_t nArg5) {
    m_nFieldF0 = 0;
    m_pVfxEntry = &g_pVfxRulesTable->m_pVfxEntries[nVfxId];

    int32_t bInfinite = m_pVfxEntry->m_nDurationFlag < 0;
    if (InitializeModel(
            m_pVfxEntry->m_sModelName.CStr(),
            nArg2,
            nArg3,
            m_pVfxEntry->m_nField0C,
            m_pVfxEntry->m_nField10,
            bInfinite,
            m_pVfxEntry->m_nField50)) {
        m_nFieldD4 = nArg4;
        m_nFieldE0 = nArg5;
        m_bFieldDC = 0;
        m_nFieldD8 = 0;
        m_pRenderNode->SetEffectParameter(m_pVfxEntry->m_nField40, 1);

        if (m_pVfxEntry->m_sSoundName != "") {
            m_soundHandle.SetLooping(1);
            g_pAudioSystem->Play3DSound(&m_soundHandle, &m_pVfxEntry->m_sSoundName, GetWorldPosition(), -1);
        }

        return 1;
    }

    return 0;
}

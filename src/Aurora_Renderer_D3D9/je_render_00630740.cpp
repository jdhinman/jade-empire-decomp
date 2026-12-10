// Function: je_render_00630740
// Address:  0x00630740 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:39:30.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630740
/*
 * Notes:
 * Subsystem: Aurora Particle Emitter Detonation Trigger (`CParticleEmitter::TriggerDetonate`, Aurora_Renderer_D3D9.cpp).
 * Role: Formats a detonation event name (`"Detonate%d"` when the emitter template specifies a non-negative detonation index, otherwise `"Detonate"`), registers the detonation callback (`0x62fa40`) with the owning render scene with a `10.0f` parameter, and invokes the virtual `OnDetonated` hook (`+0xc0`).
 * 
 * Parameters & Key Struct Offsets (`CParticleEmitter*` in `ecx`):
 * - `+0x00`: vtable (`+0xc0` = `OnDetonated()`).
 * - `+0x04`: `CEmitterTemplate* m_pTemplate` (`+0xf8` = `int m_nDetonateIndex`).
 * - `+0x38`: `CRenderScene* m_pScene` (vtable `+0x64` = `RegisterCallback(pfn, szEvent, this, 10.0f, 1)`).
 * 
 * Algorithm & Codegen Details:
 * Allocates a 64-byte stack string buffer `char szEvent[64]` protected by an MSVC `/GS` security cookie (`sub esp, 0x44`, verified via `0x6b2a40`). Calls `FormatBuffer` (`0x5d5030`, bounded `snprintf` wrapper) with `"Detonate%d"` (`0x70da48`) or `"Detonate"` (`0x70da3c`), registers callback `0x62fa40` with priority/timeout `10.0f` (`0x41200000`) and flag `1`, and calls `this->OnDetonated()`.
 */

extern "C" void FormatBuffer(char* pBuf, int nMaxLen, const char* sFmt, ...);
extern "C" void OnDetonateCallback(void* pA, void* pB, void* pUser);

struct CEmitterTemplate {
    unsigned char m_pad00[0xf8];
    int m_nDetonateIndex;
};

class CRenderScene {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60();
    virtual void RegisterCallback(void (*pfn)(void*, void*, void*), const char* sName, void* pUser, float fDelay, int nFlag);
};

class CParticleEmitter {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual void Vb0(); virtual void Vb4(); virtual void Vb8(); virtual void Vbc();
    virtual void OnDetonated();

    CEmitterTemplate* m_pTemplate;
    unsigned char m_pad08[0x30];
    CRenderScene* m_pScene;

    void TriggerDetonate();
};

void CParticleEmitter::TriggerDetonate() {
    char szEvent[64];
    CEmitterTemplate* pTpl = m_pTemplate;
    if (pTpl->m_nDetonateIndex >= 0) {
        FormatBuffer(szEvent, 64, "Detonate%d", pTpl->m_nDetonateIndex);
    } else {
        FormatBuffer(szEvent, 64, "Detonate");
    }
    m_pScene->RegisterCallback(OnDetonateCallback, szEvent, this, 10.0f, 1);
    OnDetonated();
}

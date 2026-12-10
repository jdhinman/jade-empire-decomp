// Function: je_game_0049b460
// Address:  0x0049b460 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:27:19.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b460
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / World Time Scaling (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandScaleWorldTime(int nCommandId, int nNumParams) implements the NWScript command that multiplicatively scales the simulation time rate across all creatures in the active area, the player/world timer, the active area's visual scene time controller, and the sound manager's slow-motion pitch effect (used for Focus mode and scripted slow-motion).
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): CAppManager*; offset +0x9c holds CVirtualMachine*, +0xa0 holds CGameEngine* (CServerExoApp).
 * - CGameEngine: offset +0x11c holds current area object ID bitfield masked with g_nAreaBitsMask (0x7f80000) and shifted right by g_nAreaBitsShift (19).
 * - CWorldTimer (actor/player timing block): offset +0x190 stores double m_dTimeScale, offset +0x570 stores float m_fTimeScale.
 * - CSceneManager (current area): offset +0x1c8 stores ISceneTimeController* whose vtable slot +0xf0 receives ScaleTime(fScale, 3, 1).
 * - g_pSoundManager (0x76c92c): CSoundManager* notified via SetTimeScaleEffect(fCurrentScale, 0, 0) when slowed (< 1.0f) or ClearTimeScaleEffect(0, 0) when restored to 1.0f.
 * 
 * Algorithm & Side Effects:
 * 1. Pops one float parameter fScale from the NWScript VM stack; returns -100 on stack underflow.
 * 2. Clamps fScale to a minimum of 0.00001f via !(fScale > 0.00001f) to avoid zero/negative freeze or division issues.
 * 3. Queries total creature counts in the active area (flags 1 and 0 for type 2), iterates every creature timer, and multiplies m_fTimeScale by fScale while mirroring to m_dTimeScale.
 * 4. Multiplies the primary player/world timer scale by fScale, updates the active area's scene time controller, and synchronizes audio pitch scaling with the resulting world time scale.
 * 
 * Modding & Codegen Notes:
 * - Scripts that multiply time scale repeatedly rely on restoring exactly 1.0f to clear the slow-motion audio filter (exact float equality check).
 * - Compiler codegen: using inline CAppManager::GetVirtualMachine() / GetGameEngine() getters and inline CWorldTimer::GetTimeScale() / SetTimeScale() + CSceneManager::ApplyTimeScale(const float&) reproduces MSVC 7.1's exact eax/ecx/edx scratch register ring across all seven g_pAppManager loads.
 */

struct CWorldTimer {
    unsigned char m_pad00[0x190];
    double m_dTimeScale;
    unsigned char m_pad198[0x3d8];
    float m_fTimeScale;

    float GetTimeScale() { return m_fTimeScale; }
    void SetTimeScale(float fScale) {
        m_dTimeScale = fScale;
        m_fTimeScale = fScale;
    }
};

class ISceneTimeController {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad30() = 0; virtual void Pad31() = 0;
    virtual void Pad32() = 0; virtual void Pad33() = 0; virtual void Pad34() = 0; virtual void Pad35() = 0;
    virtual void Pad36() = 0; virtual void Pad37() = 0; virtual void Pad38() = 0; virtual void Pad39() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0; virtual void Pad43() = 0;
    virtual void Pad44() = 0; virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0;
    virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad50() = 0; virtual void Pad51() = 0;
    virtual void Pad52() = 0; virtual void Pad53() = 0; virtual void Pad54() = 0; virtual void Pad55() = 0;
    virtual void Pad56() = 0; virtual void Pad57() = 0; virtual void Pad58() = 0; virtual void Pad59() = 0;
    virtual void ScaleTime(float fScale, int nMode, int nFlags) = 0;
};

struct CSceneManager {
    unsigned char m_pad00[0x1c8];
    ISceneTimeController* m_pTimeController;

    void ApplyTimeScale(const float& fScale) {
        m_pTimeController->ScaleTime(fScale, 3, 1);
    }
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pOutValue);
};

class CGameEngine {
public:
    unsigned char m_pad00[0x11c];
    unsigned long m_nAreaObjectBits;

    int GetObjectCountInArea(unsigned long nAreaIndex, int nType, int bFlag);
    CWorldTimer* GetObjectTimer(int nIndex);
    CWorldTimer* GetWorldTimer();
    CSceneManager* GetSceneManager();
};

class CSoundManager {
public:
    void SetTimeScaleEffect(float fScale, int nParam1, int nParam2);
    void ClearTimeScaleEffect(int nParam1, int nParam2);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameEngine* m_pGameEngine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;
extern CSoundManager* g_pSoundManager;
extern unsigned long g_nAreaBitsMask;
extern unsigned long g_nAreaBitsShift;

class CVirtualMachineCommands {
public:
    int ExecuteCommandScaleWorldTime(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandScaleWorldTime(int nCommandId, int nNumParams) {
    float fScale;
    if (!g_pAppManager->GetVirtualMachine()->StackPopFloat(&fScale)) {
        return -100;
    }

    if (!(fScale > 0.00001f)) {
        fScale = 0.00001f;
    }

    CGameEngine* pEngine = g_pAppManager->GetGameEngine();
    unsigned long nAreaIndex = (pEngine->m_nAreaObjectBits & g_nAreaBitsMask) >> g_nAreaBitsShift;
    int nCount = pEngine->GetObjectCountInArea(nAreaIndex, 2, 1)
               + pEngine->GetObjectCountInArea(nAreaIndex, 2, 0);

    for (int i = 0; i < nCount; ++i) {
        CWorldTimer* pTimer = g_pAppManager->GetGameEngine()->GetObjectTimer(i);
        pTimer->m_fTimeScale *= fScale;
        pTimer->m_dTimeScale = pTimer->m_fTimeScale;
    }

    g_pAppManager->GetGameEngine()->GetWorldTimer()->SetTimeScale(
        g_pAppManager->GetGameEngine()->GetWorldTimer()->GetTimeScale() * fScale);

    g_pAppManager->GetGameEngine()->GetSceneManager()->ApplyTimeScale(fScale);

    float fCurrentScale = g_pAppManager->GetGameEngine()->GetWorldTimer()->GetTimeScale();
    if (fCurrentScale < 1.0f) {
        g_pSoundManager->SetTimeScaleEffect(fCurrentScale, 0, 0);
    } else if (fCurrentScale == 1.0f) {
        g_pSoundManager->ClearTimeScaleEffect(0, 0);
    }
    return 0;
}

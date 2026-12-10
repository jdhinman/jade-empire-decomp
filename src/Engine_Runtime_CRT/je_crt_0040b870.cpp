// Function: je_crt_0040b870
// Address:  0x0040b870 (842 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:48:19.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040b870
/*
 * Notes:
 * CAppBase::ActivateFocusMode (.\cappbase.cpp, lines 0xa6f and 0xabd, Engine_Runtime_CRT.cpp) activates Jade Empire's bullet-time Focus Mode for a given creature, scaling world/actor time, audio, post-processing, camera, and target lock state.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (ECX, `CAppBase*`): `m_pDataManager` (+0xa0), `m_pTutorialMgr` (+0xb4), `m_idFocusCreature` (+0xeb88), `m_idFocusTarget` (+0xec24).
 * - `idCreature` (stack arg `CObjectID`, 4 bytes with self-check copy constructor).
 * - `CNWSCreature`: `m_idSelf` (+0x08), `m_dActionTimeScale` (+0x190, 8-byte double aligning the class), `m_fFocus` (+0x48c), `m_fFocusTimeScale` (+0x49c), `m_fTimeScale` (+0x570), `m_Target` (+0x58c), `m_StatusFlags` (+0x688), `m_fPlayerFocusScale` (+0x12ec); virtual `AsCreature()` (+0x18) and `GetVisualObject()` (+0xcc).
 * - `CActiveArea`: `m_pSceneController` (+0x1c8), virtual `SetSceneTimeScale(float, int, int)` (+0xf0).
 * 
 * Algorithm & Side Effects:
 * 1. Asserts `g_pAppManager->m_pDataManager != NULL` (line 0xa6f) and exits if Focus Mode is already active (`m_idFocusCreature != g_idInvalidA`).
 * 2. Resolves `idCreature` to a `CNWSCreature*`, returning early if null or if status flag `0x42` is set.
 * 3. If `m_fFocus <= 0.0`, plays sound `0xb5` (if not already playing) and displays insufficient-focus HUD hint (`0xf`, StrRef `0x126a6`) via a stack `CFocusFeedback` object, then returns.
 * 4. Stores `m_idFocusCreature = idCreature.m_nID`, then scales `m_fTimeScale` and `m_dActionTimeScale` by `fScale = pCreature->m_fFocusTimeScale` on the player and every active creature except the focusing creature (recording `m_fPlayerFocusScale = fScale` if the player is focusing).
 * 5. Asserts the focusing creature was found (line 0xabd), caches its primary animation controller (`0xff`) time scale, sets scene time scale `(fScale, 3, 1)`, and restores the focusing creature's channel `0xff` and optional channel `0xfe` animation scales so the user moves at full speed while the world slows.
 * 6. Enables focus post-processing (`SetFocusEffect(1.0f, 1, 1)`), notifies creature event `9`, calls `OnFocusActivated()`, triggers audio focus mode `4`, sets `g_bFocusModeActive = 1`, locks `m_idFocusTarget` to the creature's current target (or self if invalid), and if the player activated Focus Mode enables focus camera and triggers tutorial hint `0x4f` on difficulties `<= 1`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a compact `0x10`-byte SEH frame for `CFocusFeedback`, uses `CObjectID`'s self-checking copy constructor at the by-value audio calls, and packs the two `GetTargetID` out-parameter temporaries with `fAnimScale`/`nCount` at `[esp+0x14]` and `[esp+0x18]`, matching all 243 instructions exactly.
 */

struct CObjectID {
    unsigned int m_nID;

    CObjectID() {}
    CObjectID(unsigned int nId) : m_nID(nId) {}
    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nID = other.m_nID;
        }
    }
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug; // +0x08
};

class CAnimController {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual void PadCc();
    virtual void PadD0();
    virtual void PadD4();
    virtual void PadD8();
    virtual void PadDc();
    virtual void PadE0();
    virtual void PadE4();
    virtual void PadE8();
    virtual void PadEc();
    virtual void PadF0();
    virtual void PadF4();
    virtual void PadF8();
    virtual void PadFc();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10c();
    virtual void Pad110();
    virtual void Pad114();
    virtual void Pad118();
    virtual void Pad11c();
    virtual void Pad120();
    virtual void Pad124();
    virtual void Pad128();
    virtual void Pad12c();
    virtual void Pad130();
    virtual void Pad134();
    virtual void Pad138();
    virtual void Pad13c();
    virtual void Pad140();
    virtual void Pad144();
    virtual void Pad148();
    virtual void Pad14c();
    virtual void Pad150();
    virtual void Pad154();
    virtual void Pad158();
    virtual void Pad15c();
    virtual void Pad160();
    virtual void Pad164();
    virtual void Pad168();
    virtual void Pad16c();
    virtual void Pad170();
    virtual void Pad174();
    virtual void Pad178();
    virtual void Pad17c();
    virtual void Pad180();
    virtual void Pad184();
    virtual void Pad188();
    virtual void Pad18c();
    virtual void Pad190();
    virtual void Pad194();
    virtual void Pad198();
    virtual void Pad19c();
    virtual void Pad1a0();
    virtual void Pad1a4();
    virtual void Pad1a8();
    virtual void Pad1ac();
    virtual void Pad1b0();
    virtual void Pad1b4();
    virtual void Pad1b8();
    virtual void Pad1bc();
    virtual void Pad1c0();
    virtual void Pad1c4();
    virtual void Pad1c8();
    virtual void Pad1cc();
    virtual void Pad1d0();
    virtual void Pad1d4();
    virtual void SetTimeScale(float fScale, int bFlag); // +0x1d8
    virtual float GetTimeScale();                       // +0x1dc
};

class CVisualObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CAnimController* GetAnimController(int nChannel); // +0x0c
};

class CSceneController {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual void PadCc();
    virtual void PadD0();
    virtual void PadD4();
    virtual void PadD8();
    virtual void PadDc();
    virtual void PadE0();
    virtual void PadE4();
    virtual void PadE8();
    virtual void PadEc();
    virtual void SetSceneTimeScale(float fScale, int nMode, int bFlag); // +0xf0
};

class CTargetSelector {
public:
    void GetTargetIDRaw(unsigned int* pOut);
    __forceinline unsigned int GetTargetID() {
        unsigned int nId;
        GetTargetIDRaw(&nId);
        return nId;
    }
};

class CStatusFlags {
public:
    int HasFlag(int nFlag);
};

class CNWSCreature {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CNWSCreature* AsCreature(); // +0x18
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual CVisualObject* GetVisualObject(); // +0xcc

    CObjectID m_idSelf;         // +0x08 (8-byte aligned class due to double)
    int m_nPad0c[96];
    double m_dActionTimeScale;  // +0x190
    int m_nPad198[189];
    float m_fFocus;             // +0x48c
    int m_nPad490[3];
    float m_fFocusTimeScale;    // +0x49c
    int m_nPad4a0[52];
    float m_fTimeScale;         // +0x570
    int m_nPad574[6];
    CTargetSelector m_Target;   // +0x58c
    int m_nPad590[62];
    CStatusFlags m_StatusFlags; // +0x688
    int m_nPad68c[792];
    float m_fPlayerFocusScale;  // +0x12ec

    void NotifyEvent(int nEvent);
    void SetFocusCamera(int bEnable);
};

class CActiveArea {
public:
    int m_nPad00[114];
    CSceneController* m_pSceneController; // +0x1c8
    CSceneController* GetSceneController() { return m_pSceneController; }
};

class CDataManager {
public:
    int m_nPad00[104];
    int m_nDifficultyLevel; // +0x1a0

    CNWSCreature* GetGameObject(const CObjectID& idObject);
    CNWSCreature* GetPlayerObject();
    int GetActiveCreatureCount();
    CNWSCreature* GetActiveCreature(int nIndex);
    CActiveArea* GetActiveArea();
};

class CTutorialManager {
public:
    void TriggerHint(int nHintId, int bFlag);
};

class CPostProcessFX {
public:
    void SetFocusEffect(float fIntensity, int nMode, int bEnable);
};

class CFocusFeedback {
public:
    CFocusFeedback() {}
    virtual ~CFocusFeedback() {}
    void ShowHint(CNWSCreature* pCreature, int nType, int nStrRef);
};

extern CExoBase* g_pExoBase;
extern CPostProcessFX* g_pPostProcessFX;
extern unsigned int g_idInvalidA;
extern unsigned int g_idInvalidB;
extern unsigned char g_bFocusModeActive;

extern "C" int __cdecl HasSoundPlaying(CObjectID idObj, int nSoundId, int nArg3);
extern "C" void __cdecl PlaySoundEffect(int nSoundId, CObjectID idObj, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7);
extern "C" void __cdecl NotifyAudioFocus(int nMode);

class CAppBase {
public:
    int m_nPad00[40];
    CDataManager* m_pDataManager;       // +0xa0
    int m_nPadA4[4];
    CTutorialManager* m_pTutorialMgr;   // +0xb4
    int m_nPadB8[15028];
    unsigned int m_idFocusCreature;     // +0xeb88
    int m_nPadEb8c[38];
    unsigned int m_idFocusTarget;       // +0xec24

    void OnFocusActivated();
    void ActivateFocusMode(CObjectID idCreature);
};

extern CAppBase* g_pAppManager;

void CAppBase::ActivateFocusMode(CObjectID idCreature) {
    CDataManager* pDataMgr = g_pAppManager->m_pDataManager;
    if (!pDataMgr) {
        g_pExoBase->m_pDebug->Assert(0xa6f, ".\\cappbase.cpp", 0);
    }

    if (m_idFocusCreature != g_idInvalidA) {
        return;
    }

    CDataManager* pMgr2 = g_pAppManager->m_pDataManager;
    CNWSCreature* pCreature = pMgr2->GetGameObject(idCreature)->AsCreature();
    if (!pCreature) {
        return;
    }

    if (pCreature->m_StatusFlags.HasFlag(0x42)) {
        return;
    }

    if (pCreature->m_fFocus <= 0.0) {
        if (!HasSoundPlaying(pCreature->m_idSelf, 0xb5, 0)) {
            PlaySoundEffect(0xb5, pCreature->m_idSelf, 0, -1, 1, 0, 1);
            CFocusFeedback feedback;
            feedback.ShowHint(pCreature, 0xf, 0x126a6);
        }
        return;
    }

    float fScale = pCreature->m_fFocusTimeScale;
    m_idFocusCreature = idCreature.m_nID;

    CNWSCreature* pFocusCreature = 0;
    CNWSCreature* pPlayer = g_pAppManager->m_pDataManager->GetPlayerObject();
    if (pPlayer->m_idSelf.m_nID == m_idFocusCreature) {
        pFocusCreature = pPlayer;
        pPlayer->m_fPlayerFocusScale = fScale;
    } else {
        pPlayer->m_fTimeScale *= fScale;
        pPlayer->m_dActionTimeScale = pPlayer->m_fTimeScale;
    }

    int nCount = pDataMgr->GetActiveCreatureCount();
    for (int i = 0; i < nCount; ++i) {
        CNWSCreature* pOther = pDataMgr->GetActiveCreature(i);
        if (pOther->m_idSelf.m_nID == m_idFocusCreature) {
            pFocusCreature = pOther;
        } else {
            pOther->m_fTimeScale *= fScale;
            pOther->m_dActionTimeScale = pOther->m_fTimeScale;
        }
    }

    if (!pFocusCreature) {
        g_pExoBase->m_pDebug->Assert(0xabd, ".\\cappbase.cpp", 0);
    }

    {
        float fAnimScale = pFocusCreature->GetVisualObject()->GetAnimController(0xff)->GetTimeScale();
        pDataMgr->GetActiveArea()->GetSceneController()->SetSceneTimeScale(fScale, 3, 1);
        pFocusCreature->GetVisualObject()->GetAnimController(0xff)->SetTimeScale(fAnimScale, 1);
        if (pFocusCreature->GetVisualObject()->GetAnimController(0xfe)) {
            pFocusCreature->GetVisualObject()->GetAnimController(0xfe)->SetTimeScale(fAnimScale, 1);
        }
    }

    g_pPostProcessFX->SetFocusEffect(1.0f, 1, 1);
    pFocusCreature->NotifyEvent(9);
    OnFocusActivated();
    NotifyAudioFocus(4);
    g_bFocusModeActive = 1;

    if (pFocusCreature->m_Target.GetTargetID() == g_idInvalidB) {
        m_idFocusTarget = m_idFocusCreature;
    } else {
        m_idFocusTarget = pFocusCreature->m_Target.GetTargetID();
    }

    if (pPlayer == pFocusCreature) {
        pPlayer->SetFocusCamera(1);
        if (m_pDataManager->m_nDifficultyLevel <= 1) {
            m_pTutorialMgr->TriggerHint(0x4f, 0);
        }
    }
}

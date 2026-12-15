// Function: je_crt_0050c9b0
// Address:  0x0050c9b0 (469 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:11:40.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050c9b0
/*
 * Notes:
 * Effect-application handler registered in the CGameEffectApplierRemover dispatch table at slot 0x34 (table byte offset +0xd0) for timed visual stun/feedback effects.
 * 
 * Parameters:
 * - pObject (CGameObject*): target game object; validated non-null and checked via virtual AsCreature() (vtable +0x18).
 * - pEffect (CGameEffect*): effect instance; reads visual effect ID at offset +0xd8.
 * - bLoadingGame (int): standard effect-applier flag (unused here).
 * 
 * Algorithm & Side Effects:
 * 1. Guards against null pObject, non-creature targets, and null pEffect, returning the global effect-success code (g_nEffectAppliedResult, initialized to 1).
 * 2. Fetches the active player creature via g_pAppGlobals->GetClientApp()->GetActiveCreature() (offset +0xa0) and computes squared 3D distance between positions at +0x44/+0x48/+0x4c.
 * 3. If squared distance <= 31.4721f (approx. 5.61^2 meters), clears and adds the visual effect at CGameCreature+0x688 with a 5.0f second duration, then replaces timed object effect type 0xf1 for 5000 ms using CGameObjectId at +0x08.
 * 4. When g_bCombatFeedbackEnabled is non-zero, queries creature hostility (vtable +0xc4), constructs a CLocalizedString with TLK StrRef 0x1c978 (117112) and empty override text, and dispatches floating feedback to the active creature.
 * 
 * Codegen Notes:
 * - CGameObjectId's by-value copy constructor checks (this != &rhs), producing the guarded dword copy into the call stack frame.
 * - Using an inline GetClientApp() getter plus implicit const char* -> CExoString("") temporary reproduces MSVC 7.1's exact SEH state transitions, register coloring, and 0x20-byte stack frame.
 */

struct CVector {
    float x;
    float y;
    float z;
};

struct CGameObjectId {
    unsigned int m_nId;

    CGameObjectId(const CGameObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nFlags;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const char* szText);
};

class CLocalizedString {
public:
    CExoString m_sText;
    int m_nStrRef;
    int m_nFlags;

    CLocalizedString();
};

class CVisualEffectList {
public:
    void Clear(int bForce);
    void Add(int nEffectId, float fDuration, int nParam1, int nParam2, int bFlag);
};

class CGameCreature {
public:
    virtual void SlotReserved0();
    virtual void SlotReserved1();
    virtual void SlotReserved2();
    virtual void SlotReserved3();
    virtual void SlotReserved4();
    virtual void SlotReserved5();
    virtual CGameCreature* AsCreature();
    virtual void SlotReserved7();
    virtual void SlotReserved8();
    virtual void SlotReserved9();
    virtual void SlotReserved10();
    virtual void SlotReserved11();
    virtual void SlotReserved12();
    virtual void SlotReserved13();
    virtual void SlotReserved14();
    virtual void SlotReserved15();
    virtual void SlotReserved16();
    virtual void SlotReserved17();
    virtual void SlotReserved18();
    virtual void SlotReserved19();
    virtual void SlotReserved20();
    virtual void SlotReserved21();
    virtual void SlotReserved22();
    virtual void SlotReserved23();
    virtual void SlotReserved24();
    virtual void SlotReserved25();
    virtual void SlotReserved26();
    virtual void SlotReserved27();
    virtual void SlotReserved28();
    virtual void SlotReserved29();
    virtual void SlotReserved30();
    virtual void SlotReserved31();
    virtual void SlotReserved32();
    virtual void SlotReserved33();
    virtual void SlotReserved34();
    virtual void SlotReserved35();
    virtual void SlotReserved36();
    virtual void SlotReserved37();
    virtual void SlotReserved38();
    virtual void SlotReserved39();
    virtual void SlotReserved40();
    virtual void SlotReserved41();
    virtual void SlotReserved42();
    virtual void SlotReserved43();
    virtual void SlotReserved44();
    virtual void SlotReserved45();
    virtual void SlotReserved46();
    virtual void SlotReserved47();
    virtual void SlotReserved48();
    virtual bool IsHostile();

    unsigned char m_padBase[4];
    CGameObjectId m_idObject;       // +0x08
    unsigned char m_padIdentity[0x38];
    CVector m_vPosition;            // +0x44
    unsigned char m_padBody[0x638];
    CVisualEffectList m_Visuals;    // +0x688

    void ShowFloatingFeedback(
        const CLocalizedString* pText,
        unsigned int nObjectId,
        bool bHostile,
        const CExoString& sExtra,
        int nParam4,
        const float* pfDuration,
        int nParam6,
        int nParam7,
        int nParam8,
        int nParam9,
        int nParam10);
};

class CGameObject {
public:
    virtual void SlotReserved0();
    virtual void SlotReserved1();
    virtual void SlotReserved2();
    virtual void SlotReserved3();
    virtual void SlotReserved4();
    virtual void SlotReserved5();
    virtual CGameCreature* AsCreature();
};

class CGameEffect {
public:
    unsigned char m_padHeader[0xd8];
    int m_nVisualEffectId;
};

class CClientAppManager {
public:
    CGameCreature* GetActiveCreature();
};

class CAppGlobals {
public:
    unsigned char m_padHeader[0xa0];
    CClientAppManager* m_pClientApp;

    CClientAppManager* GetClientApp() {
        return m_pClientApp;
    }
};

extern CAppGlobals* g_pAppGlobals;
extern int g_bCombatFeedbackEnabled;
extern int g_nEffectAppliedResult;

extern void __cdecl ClearTimedObjectEffect(CGameObjectId idObject, int nEffectType, int bFlag);
extern void __cdecl ApplyTimedObjectEffect(int nEffectType, CGameObjectId idObject, int nParam2, int nDurationMs, int nParam4, int nParam5, int nParam6);

int __stdcall OnEffectAppliedVisualStun(CGameObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    if (pObject != 0 && pObject->AsCreature() != 0 && pEffect != 0) {
        CGameCreature* pCreature = pObject->AsCreature();
        int nEffectParam = pEffect->m_nVisualEffectId;
        float fDuration = 5.0f;

        CGameCreature* pActive = g_pAppGlobals->GetClientApp()->GetActiveCreature();
        float dz = pActive->m_vPosition.z - pCreature->m_vPosition.z;
        float dy = pActive->m_vPosition.y - pCreature->m_vPosition.y;
        float dx = pActive->m_vPosition.x - pCreature->m_vPosition.x;
        if (dx * dx + dy * dy + dz * dz <= 31.4721f) {
            pCreature->m_Visuals.Clear(0);
            pCreature->m_Visuals.Add(nEffectParam, fDuration, -1, -1, 0);
            ClearTimedObjectEffect(pCreature->m_idObject, 0xf1, 1);
            ApplyTimedObjectEffect(0xf1, pCreature->m_idObject, 0, 5000, 1, 0, 1);
            if (g_bCombatFeedbackEnabled != 0) {
                unsigned int nObjectId = pCreature->m_idObject.m_nId;
                bool bHostile = pCreature->IsHostile();
                CLocalizedString locStr;
                locStr.m_nStrRef = 0x1c978;
                locStr.m_sText = "";
                g_pAppGlobals->GetClientApp()->GetActiveCreature()->ShowFloatingFeedback(
                    &locStr,
                    nObjectId,
                    bHostile,
                    "",
                    0,
                    &fDuration,
                    1,
                    0,
                    1,
                    1,
                    0);
            }
        }
    }
    return g_nEffectAppliedResult;
}

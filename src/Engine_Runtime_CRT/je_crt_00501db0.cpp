// Function: je_crt_00501db0
// Address:  0x00501db0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:57:04.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501db0
/*
 * Notes:
 * Member function, this in ECX, no stack arguments. It clears +0xc4, then returns if +0xc0 is already set or the check at 0x0050f050 returns 0. The object id at +0x18 is looked up through app+0xa0. The mode at +0x34 becomes 0 if the object exists and its virtual slot +0x28 returns nonzero, or if the mode is 3. Mode 2 becomes 0 when the integer at +0x0c is 0x13 or 0x29 and 1 otherwise. If the result is 1, the cdecl function at 0x0050f350 is called with this, +0xc0 is set to 1, and a free function with no arguments is tail-called. Names, including pause and effect, are inferred placeholders; offsets, constants and control flow come from the listing.
 */

class CObjectId {
public:
    unsigned long m_nId;
};

class CNWSObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual int IsPlayerCharacter(); // +0x28
};

class CClientExoApp {
public:
    CNWSObject* GetGameObject(const CObjectId& oidObject);
};

class CAppManager {
public:
    char m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp; // +0xa0

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CGameEffect;

extern void __cdecl PauseEffect(CGameEffect* pEffect);
extern void __cdecl RefreshEffects();

class CGameEffect {
public:
    char m_pad00[0x0c];
    int m_nEffectType;      // +0x0c
    char m_pad10[0x08];
    CObjectId m_oidTarget;  // +0x18
    char m_pad1c[0x18];
    int m_nPauseMode;       // +0x34
    char m_pad38[0x88];
    int m_bPaused;          // +0xc0
    int m_nPauseTime;       // +0xc4

    int CanPause();
    void UpdatePause();
};

void CGameEffect::UpdatePause() {
    m_nPauseTime = 0;
    if (m_bPaused || !CanPause()) {
        return;
    }

    CNWSObject* pTarget = g_pAppManager->GetClientExoApp()->GetGameObject(m_oidTarget);
    if (pTarget && pTarget->IsPlayerCharacter()) {
        m_nPauseMode = 0;
    } else if (m_nPauseMode == 3) {
        m_nPauseMode = 0;
    } else if (m_nPauseMode == 2) {
        if (m_nEffectType == 0x13 || m_nEffectType == 0x29) {
            m_nPauseMode = 0;
        } else {
            m_nPauseMode = 1;
        }
    }

    if (m_nPauseMode == 1) {
        PauseEffect(this);
        m_bPaused = 1;
        RefreshEffects();
    }
}

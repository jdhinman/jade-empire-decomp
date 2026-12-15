// Function: je_game_0068df20
// Address:  0x0068df20 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:21:52.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068df20
/*
 * Notes:
 * Minigame object animation callback registered for the "doneimpact" model event on CMGObject instances in BioWare_GameLogic.cpp (Jade Empire minigame subsystem).
 * 
 * Parameters & Offsets:
 * - __cdecl callback (CAuroraModel* pModel, const char* szEventName, void* pUserData), casting pUserData to CMGObject*.
 * - CMGObject+0x10: CAuroraModel* m_pModel (null-checked).
 * - CMGObject+0x3c: void* m_pImpactCallbackHandle (unregistered via m_pModel vtable+0x68).
 * - CMGObject+0x6c: const char* m_szDeathSound (sound resource name).
 * - CMGObject+0x70: CSoundObject m_soundObject (embedded sound object).
 * - CMGObject+0xd4: int m_nImpactState (always cleared to 0 on entry).
 * 
 * Behavior & Codegen:
 * Resets m_nImpactState to 0. If m_pModel is non-null, stops m_soundObject via Stop(1), constructs a block-scoped 12-byte CExoString from m_szDeathSound, queries CMGObject::GetPosition() (Vector3 hidden sret), calls g_pAudioManager->PlaySound(&m_soundObject, sSoundName, pos, -1), and destroys sSoundName. Then removes m_pImpactCallbackHandle if set, calls m_pModel vtable+0x1e8, and invokes virtual CMGObject::OnDoneImpact() (vtable+0x20). A nested block for sSoundName avoids caching the ctor return in ebx and matches the 0x18-byte SEH frame.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nCategory;

    CExoString(const char* szSource);
    ~CExoString();
};

class CSoundObject {
public:
    unsigned char m_pad00[0x64];
    void Stop(int nImmediate);
};

class CAudioManager {
public:
    void PlaySound(CSoundObject* pSoundObject, const CExoString& sSoundName, Vector3 vPosition, int nChannel);
};

extern CAudioManager* g_pAudioManager;

class CAuroraModel {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void RemoveEventCallback(void* pHandle);
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual void VFunc56() {}
    virtual void VFunc57() {}
    virtual void VFunc58() {}
    virtual void VFunc59() {}
    virtual void VFunc60() {}
    virtual void VFunc61() {}
    virtual void VFunc62() {}
    virtual void VFunc63() {}
    virtual void VFunc64() {}
    virtual void VFunc65() {}
    virtual void VFunc66() {}
    virtual void VFunc67() {}
    virtual void VFunc68() {}
    virtual void VFunc69() {}
    virtual void VFunc70() {}
    virtual void VFunc71() {}
    virtual void VFunc72() {}
    virtual void VFunc73() {}
    virtual void VFunc74() {}
    virtual void VFunc75() {}
    virtual void VFunc76() {}
    virtual void VFunc77() {}
    virtual void VFunc78() {}
    virtual void VFunc79() {}
    virtual void VFunc80() {}
    virtual void VFunc81() {}
    virtual void VFunc82() {}
    virtual void VFunc83() {}
    virtual void VFunc84() {}
    virtual void VFunc85() {}
    virtual void VFunc86() {}
    virtual void VFunc87() {}
    virtual void VFunc88() {}
    virtual void VFunc89() {}
    virtual void VFunc90() {}
    virtual void VFunc91() {}
    virtual void VFunc92() {}
    virtual void VFunc93() {}
    virtual void VFunc94() {}
    virtual void VFunc95() {}
    virtual void VFunc96() {}
    virtual void VFunc97() {}
    virtual void VFunc98() {}
    virtual void VFunc99() {}
    virtual void VFunc100() {}
    virtual void VFunc101() {}
    virtual void VFunc102() {}
    virtual void VFunc103() {}
    virtual void VFunc104() {}
    virtual void VFunc105() {}
    virtual void VFunc106() {}
    virtual void VFunc107() {}
    virtual void VFunc108() {}
    virtual void VFunc109() {}
    virtual void VFunc110() {}
    virtual void VFunc111() {}
    virtual void VFunc112() {}
    virtual void VFunc113() {}
    virtual void VFunc114() {}
    virtual void VFunc115() {}
    virtual void VFunc116() {}
    virtual void VFunc117() {}
    virtual void VFunc118() {}
    virtual void VFunc119() {}
    virtual void VFunc120() {}
    virtual void VFunc121() {}
    virtual void RemoveFromScene();
};

class CMGObject {
public:
    unsigned char m_pad04[0x0c];
    CAuroraModel* m_pModel;
    unsigned char m_pad14[0x28];
    void* m_pImpactCallbackHandle;
    unsigned char m_pad40[0x2c];
    const char* m_szDeathSound;
    CSoundObject m_soundObject;
    int m_nImpactState;

    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void OnDoneImpact();

    Vector3 GetPosition();
};

void __cdecl OnDoneImpactCallback(CAuroraModel* pModel, const char* szEventName, void* pUserData) {
    CMGObject* pObject = (CMGObject*)pUserData;
    pObject->m_nImpactState = 0;

    if (pObject->m_pModel != 0) {
        pObject->m_soundObject.Stop(1);
        {
            CExoString sSoundName(pObject->m_szDeathSound);
            g_pAudioManager->PlaySound(&pObject->m_soundObject, sSoundName, pObject->GetPosition(), -1);
        }

        if (pObject->m_pImpactCallbackHandle != 0) {
            pObject->m_pModel->RemoveEventCallback(pObject->m_pImpactCallbackHandle);
            pObject->m_pImpactCallbackHandle = 0;
        }

        pObject->m_pModel->RemoveFromScene();
        pObject->OnDoneImpact();
    }
}

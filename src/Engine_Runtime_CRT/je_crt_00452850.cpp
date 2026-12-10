// Function: je_crt_00452850
// Address:  0x00452850 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:36:56.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00452850
/*
 * Notes:
 * CSceneActorList::RemoveActorByName searches a cutscene/scene actor array for an entry matching the given CExoString name, pauses and detaches its associated models and scene node if still attached, and deletes the actor object.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CSceneActorList*`, in `ecx`/`ebx`): `CExoArrayList<CSceneActor*>` layout (`m_nNum` at `+0x00`, `m_nAllocated` at `+0x04`, `m_pElements` at `+0x08`).
 * - `sName` (`const CExoString&`, `ebp`): target actor name compared via `CExoString::operator==` (`0x653860`).
 * - `CSceneActor` (`esi`): stores `CAurModel* m_pPrimaryModel` at `+0x08`, optional `CAurModel* m_pSecondaryModel` at `+0x0c`, `CExoString m_sName` at `+0x18`, `m_bDetached` at `+0x3c`, and a non-virtual destructor `~CSceneActor()`.
 * - `CSceneNode` (`edi`): stores `m_nFlags` at `+0x04` and virtual `DetachFromScene()` at vtable `+0x18`.
 * - `CAurModel`: exposes `PlayAnimation(...)` at vtable `+0x18`, `StopChannelA()` at `+0x1b8`, and `StopChannelB()` at `+0x1c0`.
 * 
 * Algorithm & Side Effects:
 * Scans `i = 0 .. m_nNum - 1` using bounds-checked `operator[]` (asserting at `exobase.h:1835`), recording the last non-null entry whose `m_sName == sName`. If found and `m_bDetached == 0`, locates its `CSceneNode` via `g_pAppManager->m_pClientApp->FindActorNode(pFound)`, clears bit 3 (`~8u`) of `m_nFlags` if non-null, plays `"pause"` (`1.0f, 64, 0.0f, -1.0f, 0`) and stops channels A/B on `m_pPrimaryModel` and optional `m_pSecondaryModel`, and calls `pNode->DetachFromScene()`. Finally calls `delete pFound` and returns `1`.
 * 
 * Codegen Notes:
 * Keeping the three indexed `(*this)[i]` accesses in the search loop and using a non-virtual `~CSceneActor()` reproduces all 115 instructions on Turn 1.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    int operator==(const CExoString& rhs) const;
};

class CAurModel {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nFlags, float fBlend, float fLoop, int nArg6);
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void StopChannelA();
    virtual void VSlot111();
    virtual void StopChannelB();
};

class CSceneActor {
public:
    int m_nPad0[2];
    CAurModel* m_pPrimaryModel;
    CAurModel* m_pSecondaryModel;
    int m_nPad10[2];
    CExoString m_sName;
    int m_nPad24[6];
    int m_bDetached;

    ~CSceneActor();
};

class CSceneNode {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void DetachFromScene();

    unsigned int m_nFlags;
};

class CClientExoApp {
public:
    CSceneNode* FindActorNode(CSceneActor* pActor);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientApp;
};

extern CAppManager* g_pAppManager;

class CSceneActorList {
public:
    int m_nNum;
    int m_nAllocated;
    CSceneActor** m_pElements;

    CSceneActor*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    int RemoveActorByName(const CExoString& sName);
};

int CSceneActorList::RemoveActorByName(const CExoString& sName) {
    CSceneActor* pFound = 0;

    for (int i = 0; i < m_nNum; ++i) {
        if ((*this)[i] != 0 && (*this)[i]->m_sName == sName) {
            pFound = (*this)[i];
        }
    }

    if (pFound != 0) {
        if (pFound->m_bDetached == 0) {
            CSceneNode* pNode = g_pAppManager->m_pClientApp->FindActorNode(pFound);
            if (pNode != 0) {
                pNode->m_nFlags &= ~8u;
            }
            pFound->m_pPrimaryModel->PlayAnimation("pause", 1.0f, 64, 0.0f, -1.0f, 0);
            pFound->m_pPrimaryModel->StopChannelA();
            pFound->m_pPrimaryModel->StopChannelB();
            if (pFound->m_pSecondaryModel != 0) {
                pFound->m_pSecondaryModel->PlayAnimation("pause", 1.0f, 64, 0.0f, -1.0f, 0);
                pFound->m_pSecondaryModel->StopChannelA();
                pFound->m_pSecondaryModel->StopChannelB();
            }
            pNode->DetachFromScene();
        }
        delete pFound;
    }

    return 1;
}

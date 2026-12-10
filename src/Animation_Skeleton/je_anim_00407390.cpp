// Function: je_anim_00407390
// Address:  0x00407390 (989 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:36:14.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00407390
/*
 * Notes:
 * `CAnimationSystem::PruneFinishedAnimations` (`0x00407390`, `__thiscall`, 2 parameters: `CGameObject* pObj`, `CExoArrayList<CAnimationInstance*>* pAnimList`, returns `int`) reconciles an object's tracked animation instance list against the animations currently active on its model's animation controller, deleting and removing any completed instances.
 * 
 * ### Data Layout & Fields
 * - `CAnimationSystem`: `int m_bDeferring` (`+0x04`), `CExoArrayList<CAnimationInstance*> m_aTrackedAnims` (`+0x24`), and `CExoArrayList<SDeferredPrune> m_aDeferredPrunes` (`+0x30`, 8-byte `{ CGameObject*, CExoArrayList<CAnimationInstance*>* }` entries).
 * - `CAnimationInstance`: `int m_nAnimId` (`+0x04`), `int m_nSubId` (`+0x18`), and `unsigned int m_nFlags` (`+0x1C`, where bit `0x00010000` marks prune-pending, bit `0x00020000` indicates registration in `m_aTrackedAnims`, and bits `0x00C00000` protect persistent/exempt animations from pruning).
 * - `CGameObject::GetModel()` is at vtable `+0xCC`; `CModel::GetAnimController(0xFF)` is at vtable `+0x0C`; `CAnimController::GetNumActiveAnims()` is at vtable `+0x34` and `GetActiveAnimInfo(...)` is at vtable `+0x38`.
 * 
 * ### Algorithm & Side Effects
 * 1. If `m_bDeferring` is non-zero, queues `{ pObj, pAnimList }` onto `m_aDeferredPrunes` (`0x00406500`) and immediately returns `pAnimList->m_nNumElements`.
 * 2. Asserts `pObj && pObj->GetModel()` (`.\\canimationsystem.cpp:0x4bc`) and obtains `pAnimCtrl = pObj->GetModel()->GetAnimController(0xFF)`, asserting non-null (`0x4c5`).
 * 3. First pass (`i = 0 .. m_nNumElements - 1`): purges any unexpected NULL entries in a `while ((*pAnimList)[i] == 0)` loop by logging `"Purging mystery NULL animation"` (`0x4cf`), calling `pAnimList->RemoveAt(i)`, and returning `i` immediately if `i == m_nNumElements`. For each valid entry whose `(m_nFlags & 0x00C00000) == 0`, sets the prune candidate bit `0x00010000`.
 * 4. Second pass: iterates backwards through active animations on `pAnimCtrl`, queries `GetActiveAnimInfo(nActiveIdx, &szAnimName, ...)`, and scans backwards through `pAnimList`. If `strcmp(szAnimName, GetAnimationName(pAnim->m_nAnimId, pAnim->m_nSubId).CStr()) == 0 && (pAnim->m_nFlags & 0x00010000)`, clears `0x00010000` and breaks to the next active animation.
 * 5. Third pass: iterates backwards through `pAnimList`, deleting any `CAnimationInstance` that still has `0x00010000` set (inlined `~CAnimationInstance()` decrements global counter `0x0076ac5c`, asserts `!pAnimSys->m_bDeferring` at `0xee` if bit `0x00020000` is set, clears `0x00020000`, removes itself from `m_aTrackedAnims`, and calls `operator delete`) and calling `pAnimList->RemoveAt(k)`. Returns the final `pAnimList->m_nNumElements`.
 * 
 * ### Compiler & Codegen Notes
 * - Compiled with MSVC 7.1 `/O2 /Oi /EHsc /G7`, `0x30`-byte local frame with shrink-wrapped callee-saved pushes (`esi`, `edi`, `ebx`, `ebp`), 1 SEH state with a `$S` conditional-destructor guard bitmask at `[esp+0x00]` for the temporary `CExoString` inside the short-circuit `&&` expression, and inlined `strcmp`.
 * - Using `CExoBase::GetDebug()` evaluates `g_pExoBase->m_pDebug` before pushing `Assert` arguments so `push edi` (known zero) matches L53, and returning `i` on the empty-after-purge path preserves the inline epilogue at L91–L99.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    const char* CStr() const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
    void LogError(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
    CExoDebug* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->GetDebug()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int nIndex);
    void Remove(const T& item);
    void Add(const T& item);
};

class CAnimController {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual int GetNumActiveAnims(); // +0x34
    virtual int GetActiveAnimInfo(int nIdx, const char** pName, int* p1, int* p2, int* p3, int* p4); // +0x38
};

class CModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAnimController* GetAnimController(int nChannel); // +0x0C
};

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68(); virtual void VFunc6C();
    virtual void VFunc70(); virtual void VFunc74(); virtual void VFunc78(); virtual void VFunc7C();
    virtual void VFunc80(); virtual void VFunc84(); virtual void VFunc88(); virtual void VFunc8C();
    virtual void VFunc90(); virtual void VFunc94(); virtual void VFunc98(); virtual void VFunc9C();
    virtual void VFuncA0(); virtual void VFuncA4(); virtual void VFuncA8(); virtual void VFuncAC();
    virtual void VFuncB0(); virtual void VFuncB4(); virtual void VFuncB8(); virtual void VFuncBC();
    virtual void VFuncC0(); virtual void VFuncC4(); virtual void VFuncC8();
    virtual CModel* GetModel(); // +0xCC
};

class CAnimationInstance;
class CAnimationSystem;

class CClientApp {
public:
    unsigned char m_pad0000[0xEBA0];
    CAnimationSystem* m_pAnimSystem; // +0xEBA0
};

extern CClientApp* g_pClientApp;
extern int g_nAnimInstanceCount;

struct SDeferredPrune {
    CGameObject* m_pObject;
    CExoArrayList<CAnimationInstance*>* m_pAnimList;
};

class CAnimationSystem {
public:
    int m_nUnknown00;                                      // +0x00
    int m_bDeferring;                                      // +0x04
    unsigned char m_pad08[0x1C];                           // +0x08..+0x23
    CExoArrayList<CAnimationInstance*> m_aTrackedAnims;    // +0x24..+0x2F
    CExoArrayList<SDeferredPrune> m_aDeferredPrunes;       // +0x30..+0x3B

    CExoString GetAnimationName(int nAnimId, int nSubId);
    int PruneFinishedAnimations(CGameObject* pObj, CExoArrayList<CAnimationInstance*>* pAnimList);
};

class CAnimationInstance {
public:
    int m_nUnknown00;              // +0x00
    int m_nAnimId;                 // +0x04
    unsigned char m_pad08[0x10];   // +0x08..+0x17
    int m_nSubId;                  // +0x18
    unsigned int m_nFlags;         // +0x1C

    ~CAnimationInstance() {
        g_nAnimInstanceCount--;
        if (m_nFlags & 0x00020000) {
            CAnimationSystem* pAnimSys = g_pClientApp->m_pAnimSystem;
            if (pAnimSys->m_bDeferring) {
                g_pExoBase->GetDebug()->Assert(0xee, ".\\canimationsystem.cpp", 0);
            }
            m_nFlags &= ~0x00020000;
            pAnimSys->m_aTrackedAnims.Remove(this);
        }
    }
};

int CAnimationSystem::PruneFinishedAnimations(CGameObject* pObj, CExoArrayList<CAnimationInstance*>* pAnimList)
{
    if (m_bDeferring) {
        SDeferredPrune deferred;
        deferred.m_pObject = pObj;
        deferred.m_pAnimList = pAnimList;
        m_aDeferredPrunes.Add(deferred);
        return pAnimList->m_nNumElements;
    }

    if (!pObj || !pObj->GetModel()) {
        g_pExoBase->GetDebug()->Assert(0x4bc, ".\\canimationsystem.cpp", 0);
    }

    CAnimController* pAnimCtrl = pObj->GetModel()->GetAnimController(0xFF);
    if (!pAnimCtrl) {
        g_pExoBase->GetDebug()->Assert(0x4c5, ".\\canimationsystem.cpp", 0);
    }

    for (int i = 0; i < pAnimList->m_nNumElements; i++) {
        while ((*pAnimList)[i] == 0) {
            g_pExoBase->GetDebug()->LogError(0x4cf, ".\\canimationsystem.cpp", "Purging mystery NULL animation");
            pAnimList->RemoveAt(i);
            if (i == pAnimList->m_nNumElements) {
                return i;
            }
        }
        if (((*pAnimList)[i]->m_nFlags & 0x00C00000) == 0) {
            (*pAnimList)[i]->m_nFlags |= 0x00010000;
        }
    }

    for (int nActiveIdx = pAnimCtrl->GetNumActiveAnims() - 1; nActiveIdx >= 0; nActiveIdx--) {
        int nParam1;
        int nParam2;
        int nParam3;
        int nParam4;
        const char* szAnimName;
        if (pAnimCtrl->GetActiveAnimInfo(nActiveIdx, &szAnimName, &nParam1, &nParam2, &nParam3, &nParam4)) {
            int nNum = pAnimList->m_nNumElements;
            for (int j = nNum - 1; j >= 0; j--) {
                CAnimationInstance* pAnim = (*pAnimList)[j];
                if (strcmp(szAnimName, GetAnimationName(pAnim->m_nAnimId, pAnim->m_nSubId).CStr()) == 0 &&
                    (pAnim->m_nFlags & 0x00010000)) {
                    pAnim->m_nFlags &= ~0x00010000;
                    break;
                }
            }
        }
    }

    for (int k = pAnimList->m_nNumElements - 1; k >= 0; k--) {
        if ((*pAnimList)[k]->m_nFlags & 0x00010000) {
            delete (*pAnimList)[k];
            pAnimList->RemoveAt(k);
        }
    }

    return pAnimList->m_nNumElements;
}

// Function: je_crt_004fba80
// Address:  0x004fba80 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:56:37.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fba80
/*
 * Notes:
 * Subsystem: Engine Runtime / Tracked Object Group Active-Member Query (Engine_Runtime_CRT.cpp).
 * Role: CObjectGroupTracker::HasAnyActiveMember() iterates through a tracked list of Aurora object IDs, resolving each object via the game engine and returning 1 as soon as any member reports a non-zero state from virtual method +0x28.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CObjectGroupTracker*.
 *   - +0x28: CObjectIdList m_aObjectIds (bounds-checked dynamic array: +0x28 m_nNum, +0x2c m_nArraySize, +0x30 unsigned long* m_pData).
 * - g_pExoBase (0x76c588): +0x08 holds CExoDebug* whose Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) (0x6531f0) fires on out-of-bounds array indexing.
 * - g_pAppManager (0x76c924): +0xa0 holds CGameEngine* (GetGameObject at 0x461950).
 * - CGameObject: vtable +0x28 (index 10) implements virtual int IsActiveState().
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bResult = 0 and loops i from 0 to m_aObjectIds.m_nNum - 1.
 * 2. Indexes m_aObjectIds[i] via bounds-checked operator[] and resolves pObj = g_pAppManager->GetGameEngine()->GetGameObject(&m_aObjectIds[i]).
 * 3. If pObj is non-NULL and pObj->IsActiveState() != 0, sets bResult = 1 and breaks out of the loop.
 * 4. Returns bResult (0 if no active members or list empty, 1 on first match).
 * 
 * Edge Cases & Modding Notes:
 * - Safely skips invalid or despawned object IDs in the tracked list where GetGameObject returns NULL.
 * - Compiler codegen: assigning `bResult = 1; break;` with a single `return bResult` allocates bResult in EBX (emitting dual return epilogues `mov eax, ebx` and `mov eax, 1`), and inline `CAppManager::GetGameEngine()` matches the exact EDX/ECX/EAX sequence across all 45 instructions.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0;
    virtual int IsActiveState() = 0;
};

class CGameEngine {
public:
    CGameObject* GetGameObject(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameEngine* m_pGameEngine;

    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

struct CObjectIdList {
    int m_nNum;
    int m_nArraySize;
    unsigned long* m_pData;

    unsigned long& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CObjectGroupTracker {
public:
    unsigned char m_pad00[0x28];
    CObjectIdList m_aObjectIds;

    int HasAnyActiveMember();
};

int CObjectGroupTracker::HasAnyActiveMember() {
    int bResult = 0;
    for (int i = 0; i < m_aObjectIds.m_nNum; ++i) {
        CGameObject* pObj = g_pAppManager->GetGameEngine()->GetGameObject(&m_aObjectIds[i]);
        if (pObj != 0 && pObj->IsActiveState() != 0) {
            bResult = 1;
            break;
        }
    }
    return bResult;
}

// Function: je_crt_00406960
// Address:  0x00406960 (487 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:26:10.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406960
/*
 * Notes:
 * CAnimManager::FindActiveAnimEntry(CGameObject* pObject) searches a game object's active model animations in reverse order and returns the first matching CAnimEntry* registered in the animation manager's per-object table.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CAnimManager*`): animation manager exposing `FindObjectIndex(CObjectID)` (`0x406880`) and `GetAnimName(int, int)` (`0x406280`).
 * - Stack argument (`ret 0x4`): `pObject` (`CGameObject*`), queried via virtual slot `+0xcc` (`GetModel()`) and `m_oidSelf` (`CObjectID` at `+0x08`).
 * - `CAuroraModel`: virtual slot `+0x0c` (`GetAnimController(0xff)`).
 * - `CAuroraAnimController`: virtual slot `+0x34` (`GetActiveAnimCount()`) and `+0x38` (`GetActiveAnimInfo(i, &szName, &out1, &out2, &out3, &out4)`).
 * - Global `g_aObjectAnimTable` (`0x76ac60`): indexed via `operator[](nObjIndex)` (`0x40a8e0`) to obtain `CObjectAnimRecord*` containing `CExoArrayList<CAnimEntry*> m_aEntries` at `+0x08`. Each `CAnimEntry` holds animation ID fields at `+0x04` and `+0x18`.
 * 
 * Algorithm & Edge Cases:
 * - Returns `0` immediately if `pObject == 0`, `pObject->GetModel() == 0`, `GetAnimController(0xff) == 0`, or `FindObjectIndex(pObject->m_oidSelf) < 0`.
 * - Iterates active animation slots from `count - 1` down to `0`; for each valid `GetActiveAnimInfo` entry, scans `aEntries` in reverse (`nCount - 1` down to `0`) with inlined `exobase.h:1835` bounds checks and compares `szAnimName` against `GetAnimName(pEntry->m_nField04, pEntry->m_nField18).CStr()` via inlined `strcmp`.
 * - Returns the first matching `CAnimEntry*`, or `0` if none match.
 * 
 * Codegen Notes:
 * - `CObjectID` self-check copy constructor (`cmp ecx, eax; je`), `int nCount = aEntries.m_nCount` (`lea ebp, [eax-1]`), and short-circuit `&&` emitting the 4-byte conditional destructor bitflag (`[esp+0x10]`) for the by-value 12-byte `CExoString` temporary reproduce all 158 instructions and `sub esp, 0x30` exactly.
 */

#include "je_common.h"
#include <string.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ~CExoStringObj();
    const char* CStr() const;
};

struct CObjectID {
    uint32_t m_id;

    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CAnimEntry {
public:
    unsigned char m_pad00[0x4];
    int m_nField04;
    unsigned char m_pad08[0x10];
    int m_nField18;
};

class CObjectAnimRecord {
public:
    unsigned char m_pad00[0x8];
    CExoArrayList<CAnimEntry*> m_aEntries;
};

class CObjectAnimTable {
public:
    CObjectAnimRecord*& operator[](int nIndex);
};

extern CObjectAnimTable g_aObjectAnimTable;

class CAuroraAnimController {
public:
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12();
    virtual int GetActiveAnimCount();
    virtual int GetActiveAnimInfo(int nIndex, const char** pszName, int* pOut1, int* pOut2, int* pOut3, int* pOut4);
};

class CAuroraModel {
public:
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02();
    virtual CAuroraAnimController* GetAnimController(int nMask);
};

class CGameObject {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual void VSlot004(); virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007();
    virtual void VSlot008(); virtual void VSlot009(); virtual void VSlot010(); virtual void VSlot011();
    virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014(); virtual void VSlot015();
    virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020(); virtual void VSlot021(); virtual void VSlot022(); virtual void VSlot023();
    virtual void VSlot024(); virtual void VSlot025(); virtual void VSlot026(); virtual void VSlot027();
    virtual void VSlot028(); virtual void VSlot029(); virtual void VSlot030(); virtual void VSlot031();
    virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034(); virtual void VSlot035();
    virtual void VSlot036(); virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void VSlot040(); virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043();
    virtual void VSlot044(); virtual void VSlot045(); virtual void VSlot046(); virtual void VSlot047();
    virtual void VSlot048(); virtual void VSlot049(); virtual void VSlot050();
    virtual CAuroraModel* GetModel();

    unsigned char m_pad04[0x4];
    CObjectID m_oidSelf;
};

class CAnimManager {
public:
    int FindObjectIndex(CObjectID oidObject);
    CExoStringObj GetAnimName(int nField04, int nField18);

    CAnimEntry* FindActiveAnimEntry(CGameObject* pObject);
};

CAnimEntry* CAnimManager::FindActiveAnimEntry(CGameObject* pObject) {
    if (pObject == 0 || pObject->GetModel() == 0) {
        return 0;
    }

    CAuroraAnimController* pAnimCtrl = pObject->GetModel()->GetAnimController(0xff);
    if (pAnimCtrl == 0) {
        return 0;
    }

    int nObjIndex = FindObjectIndex(pObject->m_oidSelf);
    if (nObjIndex < 0) {
        return 0;
    }

    CExoArrayList<CAnimEntry*>& aEntries = g_aObjectAnimTable[nObjIndex]->m_aEntries;
    for (int i = pAnimCtrl->GetActiveAnimCount() - 1; i >= 0; --i) {
        const char* szAnimName;
        int nOut1;
        int nOut2;
        int nOut3;
        int nOut4;
        if (pAnimCtrl->GetActiveAnimInfo(i, &szAnimName, &nOut1, &nOut2, &nOut3, &nOut4)) {
            int nCount = aEntries.m_nCount;
            for (int j = nCount - 1; j >= 0; --j) {
                CAnimEntry* pEntry = aEntries[j];
                if (pAnimCtrl != 0 && strcmp(szAnimName, GetAnimName(pEntry->m_nField04, pEntry->m_nField18).CStr()) == 0) {
                    return pEntry;
                }
            }
        }
    }

    return 0;
}

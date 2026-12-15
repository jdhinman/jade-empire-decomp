// Function: je_crt_00532530
// Address:  0x00532530 (328 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:25:56.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532530
/*
 * Notes:
 * Role and Subsystem:
 * CStylePointHelper::GetStylePointInfo (Engine_Runtime_CRT.cpp) populates a UI display record (`StylePointDisplayInfo`) for a given combat style ID on the active player creature, including its current style points, localized name, rank/level, and the corresponding `"ui_spoints_<level-1>"` icon resource string.
 * 
 * Parameters and Key Struct Offsets:
 * - `pOutInfo` (`StylePointDisplayInfo*`, stack arg 1): output record with `m_nStyleId` (`+0x00`), `m_nStylePoints` (`+0x04`), 12-byte `CExoStringObj m_sName` (`+0x08`), `m_nLevel` (`+0x14`), and 12-byte `CExoStringObj m_sIconName` (`+0x18`).
 * - `nStyleId` (`int32_t`, stack arg 2): combat style identifier (`ret 0x8`).
 * - `g_pGameApp->m_pClientExoApp` (`+0xa0`) provides `GetPlayerCreature()`.
 * - `CPlayerCreature::m_aStyles` (`+0x464`) is a bounds-checked `CStyleArrayList<CCombatStyleData*>` (`m_nCount` at `+0x464`, `m_pElements` at `+0x46c`).
 * - `CCombatStyleData` holds `uint8_t m_nLevel` (`+0x05`), `int32_t m_nStylePoints` (`+0x78`), and `CExoStringObj m_sName` (`+0x80`).
 * 
 * Algorithm and Codegen Notes:
 * Returns 0 if `pOutInfo` or the active player creature is null. Looks up `nIndex = pPlayer->GetStyleIndex(nStyleId)`, asserts on out-of-bounds access via `g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0)`, copies the style fields, and constructs `CExoStringObj("ui_spoints_") + CExoStringObj(pOutInfo->m_nLevel - 1)` inside a 3-state SEH frame (`sub esp, 0x24` for three 12-byte temporary strings). Caching `pClient = g_pGameApp->m_pClientExoApp` and reusing `pOutInfo->m_nLevel` yields an exact 95/95 instruction match.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStrRef;

    CExoStringObj(const char* pStr);
    CExoStringObj(int32_t nValue);
    ~CExoStringObj();
    CExoStringObj& operator=(const CExoStringObj& rhs);
    CExoStringObj operator+(const CExoStringObj& rhs) const;
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* pFile, const char* pMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CCombatStyleData {
public:
    unsigned char m_pad00[0x5];
    uint8_t m_nLevel;
    unsigned char m_pad06[0x72];
    int32_t m_nStylePoints;
    unsigned char m_pad7c[0x4];
    CExoStringObj m_sName;
};

template <typename T>
class CStyleArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CPlayerCreature {
public:
    unsigned char m_pad00[0x464];
    CStyleArrayList<CCombatStyleData*> m_aStyles;

    int32_t GetStyleIndex(int32_t nStyleId);
};

class CClientExoApp {
public:
    CPlayerCreature* GetPlayerCreature();
};

class CGameApp {
public:
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp;
};

extern CGameApp* g_pGameApp;

struct StylePointDisplayInfo {
    int32_t m_nStyleId;
    int32_t m_nStylePoints;
    CExoStringObj m_sName;
    int32_t m_nLevel;
    CExoStringObj m_sIconName;
};

class CStylePointHelper {
public:
    int32_t GetStylePointInfo(StylePointDisplayInfo* pOutInfo, int32_t nStyleId);
};

int32_t CStylePointHelper::GetStylePointInfo(StylePointDisplayInfo* pOutInfo, int32_t nStyleId) {
    if (!pOutInfo) {
        return 0;
    }

    CClientExoApp* pClient = g_pGameApp->m_pClientExoApp;
    CPlayerCreature* pPlayer = pClient->GetPlayerCreature();
    if (!pPlayer) {
        return 0;
    }

    int32_t nIndex = pPlayer->GetStyleIndex(nStyleId);
    CCombatStyleData* pStyle = pPlayer->m_aStyles[nIndex];

    pOutInfo->m_nStyleId = nStyleId;
    pOutInfo->m_nStylePoints = pStyle->m_nStylePoints;
    pOutInfo->m_sName = pStyle->m_sName;
    pOutInfo->m_nLevel = pStyle->m_nLevel;
    pOutInfo->m_sIconName = CExoStringObj("ui_spoints_") + CExoStringObj(pOutInfo->m_nLevel - 1);

    return 1;
}

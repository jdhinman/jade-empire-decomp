// Function: je_crt_004b8e90
// Address:  0x004b8e90 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:02:33.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b8e90
/*
 * Notes:
 * CCombatModifier::ApplyCombatModifierFlags in Engine_Runtime_CRT.cpp is a __thiscall method that reads combat modifier bitmasks from 2DA table 0xa3 (163) for row m_nModifierRow (+0x540) and updates the receiver's modifier flags and reversible blocked-group delta mask.
 * 
 * Data Structures:
 * - CCombatModifier: m_pGroupState (+0x524, CCombatGroupState*), m_nModFlags (+0x530, int bitmask), m_nGroupsBlockedDelta (+0x534, int reversible XOR delta mask), m_nModifierRow (+0x540, int 2DA row index).
 * - CCombatGroupState: m_nGroupsBlocked (+0x5c, int current blocked-group bitmask).
 * - 2DA table 0xa3 accessed via g_pTwoDimArrays->m_pTables->GetTable(0xa3).
 * 
 * Algorithm & Side Effects:
 * 1. Looks up 2DA table 0xa3; returns immediately if NULL.
 * 2. Reads "MoreModFlags" into nValue (initialized to 0) and ORs it into m_nModFlags.
 * 3. Resets m_nGroupsBlockedDelta to 0 and snapshots nCurrentGroups = m_pGroupState->m_nGroupsBlocked.
 * 4. Reads "MoreGroupsBlocked" and XORs (~nCurrentGroups & nValue) into m_nGroupsBlockedDelta to record newly blocked groups.
 * 5. Reads "LessGroupsBlocked" and XORs (nCurrentGroups & nValue) into m_nGroupsBlockedDelta to record newly unblocked groups.
 * 
 * Codegen:
 * Binding m_pGroupState to a local pointer (or inline getter) shifts MSVC 7.1's scratch-register round-robin phase by 1 at the load of m_pGroupState (eax instead of edx), matching all 82 instructions identically under /O2 /EHsc.
 */

#include <stddef.h>

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nStringId;

    CExoString(const char* sSource);
    ~CExoString();
};

class C2DA
{
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

class CTwoDimArrayList
{
public:
    C2DA* GetTable(int nTableId);
};

class CTwoDimArrays
{
public:
    CTwoDimArrayList* m_pTables;
};

extern CTwoDimArrays* g_pTwoDimArrays;

struct CCombatGroupState
{
    unsigned char m_pad00[0x5c];
    int m_nGroupsBlocked;
};

class CCombatModifier
{
public:
    unsigned char m_pad00[0x524];
    CCombatGroupState* m_pGroupState;
    unsigned char m_pad528[0x8];
    int m_nModFlags;
    int m_nGroupsBlockedDelta;
    unsigned char m_pad538[0x8];
    int m_nModifierRow;

    void ApplyCombatModifierFlags();
};

void CCombatModifier::ApplyCombatModifierFlags()
{
    C2DA* p2DA = g_pTwoDimArrays->m_pTables->GetTable(0xa3);
    if (p2DA == NULL)
    {
        return;
    }

    int nValue = 0;
    p2DA->GetINTEntry(m_nModifierRow, "MoreModFlags", &nValue);
    m_nModFlags |= nValue;

    m_nGroupsBlockedDelta = 0;
    CCombatGroupState* pState = m_pGroupState;
    int nCurrentGroups = pState->m_nGroupsBlocked;

    p2DA->GetINTEntry(m_nModifierRow, "MoreGroupsBlocked", &nValue);
    m_nGroupsBlockedDelta ^= (~nCurrentGroups & nValue);

    p2DA->GetINTEntry(m_nModifierRow, "LessGroupsBlocked", &nValue);
    m_nGroupsBlockedDelta ^= (nCurrentGroups & nValue);
}

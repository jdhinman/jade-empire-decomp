// Function: je_anim_004fc280
// Address:  0x004fc280 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:36.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fc280
/*
 * Notes:
 * Combat-group query at 0x004FC280, thiscall, one unsigned id, ret 4. It reads the holder at this+0x1b8. A null holder returns 1 immediately. Otherwise it calls ContainsObjectId on that holder; a miss returns 1. On a hit it reloads the holder and inspects the dword at holder+0xc: nonzero returns 1, zero returns 0. The twin at 0x004FC2C0 is identical except it tests holder+0x08. Callers at 0x0040F770, 0x004AB840, 0x004C0750 and 0x004C4600 treat a nonzero result as the common/fail path, so returning 0 is the interesting 'id present and field clear' case. Modders editing combat-group membership should keep the holder pointer at +0x1b8 and the two flag dwords at holder+0x08 and +0x0c. ContainsObjectId is a linear search over the embedded id array and does not mutate state. The predicate itself writes nothing; it is safe to call from AI and UI readers.
 */

struct CObjectIdSet {
    char m_pad[0xc];
    int m_nFieldC;
    int ContainsObjectId(unsigned int nId);
};

struct CCombatGroup {
    char m_pad[0x1b8];
    CObjectIdSet* m_pSet;
    int CheckIdC(unsigned int nId);
};

int CCombatGroup::CheckIdC(unsigned int nId)
{
    int nResult = 1;
    CObjectIdSet* pSet = m_pSet;
    if (pSet != 0) {
        if (pSet->ContainsObjectId(nId) != 0) {
            if (m_pSet->m_nFieldC == 0)
                nResult = 0;
        }
    }
    return nResult;
}

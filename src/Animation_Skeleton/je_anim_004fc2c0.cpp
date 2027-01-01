// Function: je_anim_004fc2c0
// Address:  0x004fc2c0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:39.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fc2c0
/*
 * Notes:
 * Combat-group query at 0x004FC2C0, thiscall, one unsigned id, ret 4. Behavior matches 0x004FC280 except the holder flag is the dword at +0x08 rather than +0x0c. Null holder, failed ContainsObjectId, or a nonzero +0x08 flag all return 1. The function returns 0 only when the holder exists, the id is present, and +0x08 is zero. The same four callers invoke both twins, so they are paired tests of two adjacent holder flags after a membership check. Modders should treat +0x08 and +0x0c as independent gate fields on the object at combat-group +0x1b8. ContainsObjectId walks the holder's id list and returns 1 on the first match. Neither twin writes memory. Because the holder pointer is reloaded after ContainsObjectId, a callee that replaced the holder would be observed by the flag test; current ContainsObjectId does not do that.
 */

struct CObjectIdSet {
    char m_pad[0x8];
    int m_nField8;
    int ContainsObjectId(unsigned int nId);
};

struct CCombatGroup {
    char m_pad[0x1b8];
    CObjectIdSet* m_pSet;
    int CheckId8(unsigned int nId);
};

int CCombatGroup::CheckId8(unsigned int nId)
{
    int nResult = 1;
    CObjectIdSet* pSet = m_pSet;
    if (pSet != 0) {
        if (pSet->ContainsObjectId(nId) != 0) {
            if (m_pSet->m_nField8 == 0)
                nResult = 0;
        }
    }
    return nResult;
}

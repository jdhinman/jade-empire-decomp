// Function: je_crt_00439580
// Address:  0x00439580 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:57:48.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439580
/*
 * Notes:
 * Adds or removes an id in the container at this+0x128; __thiscall (id, enable, qualifier), ret 0xc. A qualifier of -1 means none. When enable is nonzero the id is added with (id, -1, qualifier, 0) if the container does not hold it, or if a qualifier was given and the second lookup finds no entry for that pair. When enable is zero and a qualifier was given, a four-argument method is called with (id, qualifier, 1, 0). Without a qualifier the function rewrites its own argument slots and tail-jumps to a three-argument method with (id, 0, 1). The names feat and style are inferred placeholders; the offset, constants and branch structure come from the listing.
 */

class CFeatList {
public:
    int HasFeat(int nFeatId);
    int HasFeatForStyle(int nFeatId, int nStyleId);
    void AddFeat(int nFeatId, int nLevel, int nStyleId, int bNotify);
    void RemoveFeat(int nFeatId, int nStyleId, int bNotify, int nFlags);
    void RemoveAllFeats(int nFeatId, int bNotify, int nFlags);
};

class CCreatureFeats {
public:
    char m_pad000[0x128];
    CFeatList m_lstFeats; // +0x128

    void SetFeat(int nFeatId, int bEnable, int nStyleId);
};

void CCreatureFeats::SetFeat(int nFeatId, int bEnable, int nStyleId) {
    int bHasStyle = 0;
    if (nStyleId != -1) {
        bHasStyle = 1;
    }

    if (bEnable) {
        if (!m_lstFeats.HasFeat(nFeatId) ||
            (bHasStyle && !m_lstFeats.HasFeatForStyle(nFeatId, nStyleId))) {
            m_lstFeats.AddFeat(nFeatId, -1, nStyleId, 0);
        }
    } else if (bHasStyle) {
        m_lstFeats.RemoveFeat(nFeatId, nStyleId, 1, 0);
    } else {
        m_lstFeats.RemoveAllFeats(nFeatId, 0, 1);
    }
}

// Function: je_crt_004c54b0
// Address:  0x004c54b0 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:45:39.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c54b0
/*
 * Notes:
 * CCombatTargetSelector::SelectPreferredTarget updates the active combat target index (m_nSelectedIndex at +0x584) to match a preferred target object identifier (m_nPreferredId at +0x628) within the bounds-checked target list m_aTargets (+0x464).
 * 
 * If m_nActiveCount (+0x630) is non-positive, the method exits immediately. If selection is locked (m_bLocked at +0x588) and bForce is zero, it posts combat notification event 0x57 with flags 0x40000000 via PostCombatNotification, calls CancelSelection(), and returns early. Otherwise it refreshes the current slot via RefreshSelection(m_nSelectedIndex) and linearly scans m_aTargets[0..m_nCount-1] using the bounds-checked operator[] (asserting exobase.h line 0x72b on out-of-range access) until finding an entry whose SObjectId equals m_nPreferredId. If a match was found (i != m_nCount) and its SObjectId is valid (sign bit clear, tested via (~((unsigned int)m_nId >> 31)) & 1), m_nSelectedIndex is set to i; otherwise m_nSelectedIndex resets to 0. Modeling IsValid() with an int return type and bitwise inversion/masking reproduces MSVC 7.1's exact shr edx, 0x1f / not edx / test dl, 1 sequence.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SObjectId {
    int m_nId;
    int IsValid() const {
        return (~((unsigned int)m_nId >> 31)) & 1;
    }
};

struct STargetEntry {
    SObjectId m_ObjectId;
};

class CTargetArray {
public:
    int m_nCount;
    int m_nAllocated;
    STargetEntry** m_pElements;

    STargetEntry*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    STargetEntry** GetAt(int nIndex);
};

extern void __stdcall PostCombatNotification(int nType, int nParam1, int nParam2, int nFlags);

class CCombatTargetSelector {
public:
    unsigned char m_pad00[0x464];
    CTargetArray m_aTargets;
    unsigned char m_pad470[0x114];
    int m_nSelectedIndex;
    int m_bLocked;
    unsigned char m_pad58c[0x9c];
    int m_nPreferredId;
    unsigned char m_pad62c[0x4];
    int m_nActiveCount;

    void CancelSelection();
    void RefreshSelection(int nIndex);
    void SelectPreferredTarget(int bForce);
};

void CCombatTargetSelector::SelectPreferredTarget(int bForce) {
    if (m_nActiveCount <= 0) {
        return;
    }

    if (m_bLocked && !bForce) {
        PostCombatNotification(0x57, 1, -1, 0x40000000);
        CancelSelection();
        return;
    }

    RefreshSelection(m_nSelectedIndex);

    int i;
    for (i = 0; i < m_aTargets.m_nCount; ++i) {
        if (m_aTargets[i]->m_ObjectId.m_nId == m_nPreferredId) {
            break;
        }
    }

    if (i != m_aTargets.m_nCount && (*m_aTargets.GetAt(i))->m_ObjectId.IsValid()) {
        m_nSelectedIndex = i;
    } else {
        m_nSelectedIndex = 0;
    }
}

// Function: je_anim_00404e80
// Address:  0x00404e80 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:33.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404e80
/*
 * Notes:
 * CAnimationContainer::GetField44 at 0x00404E80 returns the integer at +0x44 of animations[index]. Layout is m_pAnimations at +0x00 and m_nCount at +0x04; each CAnimEntry is 0x50 bytes, which is why the index is scaled by 80 before adding 0x44. The check is signed: negative indices and indices >= count both call the global assert logger with line 0x263, file canimationcontainer.cpp, and a null expression pointer. The assert does not abort in this listing; execution continues and still indexes the array, so an out-of-range call can read off the end of the table after logging. The only known caller is 0x00406CD0. Modders changing animation table size must keep the 80-byte stride and the +0x44 field, and any replacement accessor should preserve the fall-through after the assert if they want binary-identical behavior. Field +0x44 is documented by LoadAnimations as m_nField44, distinct from priority at +0x34 and weight at +0x40.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    int m_nPad[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CAnimEntry {
    char m_pad[0x44];
    int m_nField44;
    char m_rest[0x50 - 0x48];
};

struct CAnimationContainer {
    CAnimEntry* m_pAnimations;
    int m_nCount;
    int GetField44(int nIndex);
};

int CAnimationContainer::GetField44(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_nCount)
        g_pExoBase->m_pDebug->Assert(0x263, ".\\canimationcontainer.cpp", 0);
    return m_pAnimations[nIndex].m_nField44;
}

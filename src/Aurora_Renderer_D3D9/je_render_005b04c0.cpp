// Function: je_render_005b04c0
// Address:  0x005b04c0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:57:16.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b04c0
/*
 * Notes:
 * Member function of a class that owns a CExoArrayList-like pointer array at offset 0x240 (m_pItems at +0x240, m_nCount at +0x244, m_nCapacity at +0x248). It scans the array once counting elements equal to the argument; if at least one is found it returns without changes. Otherwise, when count equals capacity, it calls the array's Reserve/Allocate at 0x59a2d0 with capacity doubled (or 8 when empty), then stores the pointer at m_pItems[m_nCount] and increments m_nCount. __thiscall, one stack argument, ret 0x4. The volatile read in the growth condition is a CSE barrier that reproduces the original compiler's decision to reload m_nCount instead of reusing the loop counter.
 */

struct PtrArray
{
    void** m_pItems;
    int m_nCount;
    int m_nCapacity;

    void Reserve(int n);
};

struct Host
{
    char m_pad[0x240];
    PtrArray m_array;

    void AddUnique(void* p);
};

void Host::AddUnique(void* p)
{
    PtrArray& a = m_array;
    int n = 0;
    int count = a.m_nCount;
    if (count > 0)
    {
        void** it = a.m_pItems;
        do
        {
            if (*it == p) n++;
            it++;
        } while (--count);
    }
    if (n != 0)
        return;
    // Volatile read keeps the compiler from reusing the loop counter for this compare.
    if (*(volatile int*)&a.m_nCount == a.m_nCapacity)
    {
        int cap = a.m_nCapacity ? a.m_nCapacity * 2 : 8;
        a.Reserve(cap);
    }
    a.m_pItems[a.m_nCount++] = p;
}

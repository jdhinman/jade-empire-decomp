// Function: je_ai_00401a60
// Address:  0x00401a60 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:03:11.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401a60
/*
 * Notes:
 * CIntArray is a 12-byte growable int array: +0x0 count, +0x4 capacity, +0x8 heap pointer to int items. FindOrAdd(int* pKey) walks items[0..count) and counts entries equal to *pKey; if the count is zero it calls the __thiscall member Add(pKey), which asserts count <= capacity, doubles the capacity (or uses 16) when full, grows the buffer through a helper, stores *pKey at items[count] and increments count. FindOrAdd always returns 1 (a boolean success). Calling convention is __thiscall: this in ECX, one 4-byte stack argument, callee cleans the stack (ret 4). The branch on the accumulated counter after the loop joins both paths at the epilogue, so the return value is materialized once.
 */

// Growable int array: FindOrAdd counts hits of *pKey and appends the key when
// it is missing. Always reports success (1).

struct CIntArray
{
    int m_nCount;     // +0x0
    int m_nCapacity;  // +0x4
    int *m_pItems;    // +0x8

    void Add(int *pValue);
    int FindOrAdd(int *pKey);
};

int CIntArray::FindOrAdd(int *pKey)
{
    int nFound = 0;
    for (int i = 0; i < m_nCount; i++)
    {
        if (m_pItems[i] == *pKey)
            nFound++;
    }
    if (!nFound)
        Add(pKey);
    return 1;
}

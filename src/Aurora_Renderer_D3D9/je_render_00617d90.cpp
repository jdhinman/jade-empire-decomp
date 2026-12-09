// Function: je_render_00617d90
// Address:  0x00617d90 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:43:03.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617d90
/*
 * Notes:
 * Purpose: inserts one 4-byte element into a growable array at an arbitrary index, keeping the array dense. Called from renderer code paths that build lists of handles/indices, so the ordering of elements is meaningful and must not be disturbed.
 * 
 * Signature and ABI: non-static member function (__thiscall on MSVC .NET 2003), this in ECX, two stack arguments - a const reference to the value at [esp+8] and the target index at [esp+0xc] - and the callee pops 8 bytes (ret 8). Layout assumed by the code: +0x00 pointer to the element block, +0x04 element count, +0x08 capacity in elements. Elements are 4 bytes wide, which is why indexing is scaled by 4 and the shift copies one dword per step.
 * 
 * Behaviour: compute wanted = count + 1. If wanted exceeds capacity, pick a new capacity of capacity * 2, or 8 when the array has never been allocated, then keep doubling while it is still smaller than wanted, and hand it to the out-of-line growth helper. That helper allocates the larger block, copies min(newCapacity, count) elements and frees the old block, so the reference to the incoming value stays valid across the call even when the value lives inside the array itself.
 * 
 * After growing, the count is read again (the call may have changed it), the count is bumped first, and only when count > index does the tail move: the loop walks downward from m_pData[count] to m_pData[index+1], each slot taking the element below it, so index == count simply means append and no copying happens. Finally the value is stored at the requested index. Insertion is therefore O(n) in the tail length and leaves the array dense, which is what the callers rely on when they index into it directly.
 * 
 * Codegen notes: MSVC keeps wanted in EAX across the doubling loop only when the source puts count+1 into one local; comparing against a reloaded member makes the loop re-read the count each pass. The shift loop reloads the element pointer from the object on every iteration because the store through m_pData may alias the object itself. The identical template body exists a second time in another translation unit with a different growth helper, so it is a free follow-up match.
 */

struct CIntArray {
    int* m_pData;
    int m_nCount;
    int m_nCapacity;

    void SetCapacity(int nNewCapacity);
    void Insert(const int& value, int nIndex);
};

void CIntArray::Insert(const int& value, int nIndex)
{
    int nWanted = m_nCount + 1;
    if (nWanted > m_nCapacity) {
        int nNew = m_nCapacity ? m_nCapacity * 2 : 8;
        while (nNew < nWanted)
            nNew *= 2;
        SetCapacity(nNew);
    }

    int n = m_nCount;
    m_nCount = n + 1;
    if (n > nIndex) {
        for (int i = n; i > nIndex; i--)
            m_pData[i] = m_pData[i - 1];
    }
    m_pData[nIndex] = value;
}

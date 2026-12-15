// Function: je_render_00646010
// Address:  0x00646010 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:20:29.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646010
/*
 * Notes:
 * CAuroraD3D9BucketVector::Assign is the Dinkumware STL std::vector<std::list<T>::iterator>::assign(size_type count, const value_type& val) instantiation in Aurora_Renderer_D3D9.cpp. It is called by the D3D9 renderer hash table clear() routine (0x006466b0) to reset the bucket vector at +0x10 inside the hash table to 9 copies of the list's sentinel end() iterator after freeing all list nodes.
 * 
 * Struct layout (thiscall, 16 bytes):
 * - +0x00 (m_nAllocatorPad): 4-byte allocator base padding (_Vector_val).
 * - +0x04 (m_pFirst): start of contiguous bucket iterator array (_Myfirst).
 * - +0x08 (m_pLast): one past last active bucket iterator (_Mylast).
 * - +0x0C (m_pEnd): end of allocated capacity (_Myend).
 * 
 * Parameters & ABI: __thiscall (ECX = this, ret 0x8); nCount ([esp+0x4]) is the fill count; val ([esp+0x8]) is a const reference to a 4-byte CAuroraD3D9ListIterator.
 * 
 * Algorithm & invariants:
 * 1. Copies *val into local tmp before mutating the vector to guard against self-aliasing.
 * 2. Inlines Erase(Begin(), End()), resetting m_pLast to m_pFirst without freeing capacity (elements are trivially destructible).
 * 3. Calls Insert(Begin(), nCount, tmp) (0x006456e0) to fill nCount copies of tmp, reallocating if needed.
 * 
 * Compiler codegen: Wrapping pointers in CAuroraD3D9BucketIterator and delegating Erase() to inline CopyBucketIterators() reproduces MSVC 7.1's exact un-folded cmp edx, edx copy loop and stack slot reuse for tmp.
 */

#include "je_common.h"

struct CAuroraD3D9ListNode;

struct CAuroraD3D9ListIterator {
    CAuroraD3D9ListNode* m_pNode;
};

struct CAuroraD3D9BucketIterator {
    CAuroraD3D9ListIterator* m_pPtr;

    CAuroraD3D9BucketIterator(CAuroraD3D9ListIterator* p) : m_pPtr(p) {}
    CAuroraD3D9ListIterator* Base() const { return m_pPtr; }
    bool operator!=(const CAuroraD3D9BucketIterator& rhs) const { return m_pPtr != rhs.m_pPtr; }
};

static inline CAuroraD3D9ListIterator* CopyBucketIterators(
    CAuroraD3D9ListIterator* pFirst,
    CAuroraD3D9ListIterator* pLast,
    CAuroraD3D9ListIterator* pDest) {
    for (; pFirst != pLast; ++pDest, ++pFirst) {
        *pDest = *pFirst;
    }
    return pDest;
}

class CAuroraD3D9BucketVector {
public:
    uint32_t m_nAllocatorPad;
    CAuroraD3D9ListIterator* m_pFirst;
    CAuroraD3D9ListIterator* m_pLast;
    CAuroraD3D9ListIterator* m_pEnd;

    void Insert(CAuroraD3D9BucketIterator where, uint32_t nCount, const CAuroraD3D9ListIterator& val);

    CAuroraD3D9BucketIterator Begin() { return CAuroraD3D9BucketIterator(m_pFirst); }
    CAuroraD3D9BucketIterator End() { return CAuroraD3D9BucketIterator(m_pLast); }

    CAuroraD3D9BucketIterator Erase(CAuroraD3D9BucketIterator first, CAuroraD3D9BucketIterator last) {
        if (first != last) {
            CAuroraD3D9ListIterator* pPtr = CopyBucketIterators(last.Base(), m_pLast, first.Base());
            m_pLast = pPtr;
        }
        return first;
    }

    void Assign(uint32_t nCount, const CAuroraD3D9ListIterator& val);
};

void CAuroraD3D9BucketVector::Assign(uint32_t nCount, const CAuroraD3D9ListIterator& val) {
    CAuroraD3D9ListIterator tmp = val;
    Erase(Begin(), End());
    Insert(Begin(), nCount, tmp);
}

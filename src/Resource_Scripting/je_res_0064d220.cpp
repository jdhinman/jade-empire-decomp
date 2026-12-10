// Function: je_res_0064d220
// Address:  0x0064d220 (642 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:46:03.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064d220
/*
 * Notes:
 * CTrack::Set(int32_t *pA, float *pB, int32_t n) is a __thiscall member (this in ECX, three stack args, ret 0xc) of a track-like object: vtable at +0x0, dirty byte at +0x8, then three parallel dynamic arrays at this+0x48, +0x54 and +0x60, each laid out as {pointer data; int count; int capacity}. The function marks the object dirty, and if n fits the weight array capacity at this+0x5c it just mirrors n into all three counts; otherwise it zeroes the counts, calls each array's own Allocate(n) (three distinct non-virtual callees, this in ECX, n pushed) and then stores n as each count. It then compacts the first n entries: for every pA[i] != 0 it appends the key to the int array, appends either pB[i] or the float constant 1.0f (stored as 0x3f800000) to the weight array, writes 1 into the byte flag array, and increments a running output count; the compacted count is written back to all three counts and the virtual at vtable slot 0x3c (offset 0xf0) is invoked. The 8-byte stack frame holds the byte distance between the two source pointers and the unrolled trip count, both spilled by c2 during the 4x auto-unroll plus remainder loop.
 */

template <typename Arr>
static void Grow(Arr *pArr, int32_t n) {
    pArr->Allocate(n);
    pArr->m_nCount = n;
}

#include "je_common.h"

struct CIntArray {
    int32_t *m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    CIntArray();
    void Allocate(int32_t n);
};

struct CFloatArray {
    float *m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    CFloatArray();
    void Allocate(int32_t n);
};

struct CByteArray {
    uint8_t *m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    CByteArray();
    void Allocate(int32_t n);
};

struct CTrack {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();

    uint8_t m_pad04[4];
    uint8_t m_bDirty;
    uint8_t m_pad09[0x48 - 0x09];
    CIntArray m_a;
    CFloatArray m_b;
    CByteArray m_c;

    void Set(int32_t *pA, float *pB, int32_t n);
};

void CTrack::Set(int32_t *pA, float *pB, int32_t n) {
    m_bDirty = 1;
    if (n <= m_b.m_nCapacity) {
        m_a.m_nCount = n;
        m_b.m_nCount = n;
        m_c.m_nCount = n;
    } else {
        m_a.m_nCount = 0;
        m_b.m_nCount = 0;
        m_c.m_nCount = 0;
        Grow(&m_a, n);
        Grow(&m_b, n);
        Grow(&m_c, n);
    }

    int32_t count = 0;
    int32_t i;
    if (pB != 0) {
        for (i = 0; i < n; i++) {
            if (pA[i] != 0) {
                m_a.m_pData[count] = pA[i];
                m_b.m_pData[count] = pB[i];
                m_c.m_pData[count] = 1;
                count++;
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            if (pA[i] != 0) {
                m_a.m_pData[count] = pA[i];
                m_b.m_pData[count] = 1.0f;
                m_c.m_pData[count] = 1;
                count++;
            }
        }
    }
    m_a.m_nCount = count;
    m_b.m_nCount = count;
    m_c.m_nCount = count;
    vfn_3c();
}

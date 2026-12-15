// Function: je_anim_004a67e0
// Address:  0x004a67e0 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:53:27.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a67e0
/*
 * Notes:
 * Destructor CResSkeleton::~CResSkeleton() for the Aurora Engine animation skeleton resource class (derived from CRes, size 0xa0 at offset +0x00). Invoked by the scalar deleting destructor at 0x004a68b0 when a loaded skeleton resource is released or evicted from the resource manager cache.
 * 
 * Object layout and fields:
 * - +0x00..+0x9f: CRes base class (destroyed via CRes::~CRes at 0x00651550 after member teardown).
 * - +0xa0..+0x13f: CSkeletonHierarchy m_hierarchy (0xa0 bytes, destroyed via 0x004a7290).
 * - +0x140: CSkeletonBoneData* m_pBoneData (heap array of 0x28-byte elements with non-trivial destructor 0x004a60b0).
 * - +0x144: uint32_t m_nBoneCount (number of bone data entries).
 * - +0x148: CSkeletonTrackData* m_pTrackData (heap array of 0x24-byte elements with non-trivial destructor 0x004a6070).
 * - +0x14c: uint32_t m_nTrackCount (number of track data entries).
 * 
 * Cleanup algorithm and invariants:
 * Resets the vtable pointer to CResSkeleton's vtable (0x006ecba0). If m_pBoneData is non-null, invokes delete[] (which runs __ehvec_dtor with stride 0x28 using the leading array-cookie count at [ptr-4], then frees ptr-4 via operator delete) and zeroes both m_pBoneData and m_nBoneCount inside the guard. If m_pTrackData is non-null, invokes delete[] with stride 0x24 and zeroes m_pTrackData, then unconditionally clears m_nTrackCount to 0. Finally, unwinds EH state from 1 -> 0 -> -1 while destroying m_hierarchy and the CRes base class.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /EHsc) installs a 3-state SEH frame (state 1 in body, 0 before m_hierarchy dtor, -1 before CRes dtor), caches 0 in ebx for null checks and zeroing stores, and reads the array element count from [eax-4] before calling __ehvec_dtor (0x006b2816) and operator delete (0x006b2306).
 */

#include "je_common.h"

class CRes {
public:
    unsigned char m_pad04[0x9c];

    virtual ~CRes();
};

class CSkeletonHierarchy {
public:
    unsigned char m_pad00[0xa0];

    ~CSkeletonHierarchy();
};

class CSkeletonBoneData {
public:
    unsigned char m_pad00[0x28];

    ~CSkeletonBoneData();
};

class CSkeletonTrackData {
public:
    unsigned char m_pad00[0x24];

    ~CSkeletonTrackData();
};

class CResSkeleton : public CRes {
public:
    CSkeletonHierarchy m_hierarchy;    // +0xa0
    CSkeletonBoneData* m_pBoneData;    // +0x140
    uint32_t m_nBoneCount;             // +0x144
    CSkeletonTrackData* m_pTrackData;  // +0x148
    uint32_t m_nTrackCount;            // +0x14c

    virtual ~CResSkeleton();
};

CResSkeleton::~CResSkeleton() {
    if (m_pBoneData != 0) {
        delete[] m_pBoneData;
        m_pBoneData = 0;
        m_nBoneCount = 0;
    }
    if (m_pTrackData != 0) {
        delete[] m_pTrackData;
        m_pTrackData = 0;
    }
    m_nTrackCount = 0;
}

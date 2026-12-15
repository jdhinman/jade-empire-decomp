// Function: je_anim_00404d30
// Address:  0x00404d30 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:33:58.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404d30
/*
 * Notes:
 * CSkeletonBlendController::CSkeletonBlendController (VA 0x00404d30, 148 bytes, Animation_Skeleton.cpp) is the default constructor for a 0x1C4-byte animation/skeleton blend controller containing 32 indexed 12-byte CAnimNodeSlot entries, three auxiliary 12-byte list/slot members, and scalar blending parameters.
 * 
 * Struct layout and offsets:
 * - +0x000..+0x17F (m_slots[32], CAnimNodeSlot[32]): 32 elements of 12 bytes (3 dwords each), all zero-initialized via a 32-iteration inline constructor loop.
 * - +0x180 (m_bEnabled, int32_t): initialized to 1.
 * - +0x184 (m_nActiveMode, int32_t): initialized to 0.
 * - +0x188..+0x193 (m_primaryList, CAnimNodeSlot): 12-byte subobject zero-initialized by its default constructor.
 * - +0x194..+0x19F (m_secondaryList, CAnimNodeSlot): 12-byte subobject zero-initialized by its default constructor.
 * - +0x1A0 (m_fBlendWeight, float): initialized to 0.0f.
 * - +0x1A4 (m_fBlendTimer, float): initialized to 0.0f.
 * - +0x1A8 (m_nBlendState, int32_t): initialized to 0.
 * - +0x1AC (m_nTargetState, int32_t): initialized to 0.
 * - +0x1B0 (m_fBlendRate, float): initialized to 4.0f (0x40800000).
 * - +0x1B4 (m_fBlendThreshold, float): initialized to 0.5f (0x3F000000).
 * - +0x1B8..+0x1C3 (m_overrideList, CAnimNodeSlot): 12-byte subobject zero-initialized by its default constructor.
 * 
 * Compiler codegen notes:
 * Because this is a C++ constructor (__thiscall returning `this` in EAX), MSVC 7.1 (/O2 /G7) immediately moves `this` from ECX to EAX (`mov eax, ecx`), freeing ECX to serve as the walking pointer (`lea ecx, [eax+0x8]`) for the 32-element `m_slots` constructor loop. Subobject default constructors (`m_primaryList`, `m_secondaryList`, `m_overrideList`) execute before body assignments, matching all 31 instructions and store order identically with zero stack delta.
 */

#include "je_common.h"

struct CAnimNodeSlot {
    int32_t m_nCount;
    int32_t m_nCapacity;
    void* m_pData;

    CAnimNodeSlot() : m_nCount(0), m_nCapacity(0), m_pData(0) {}
};

class CSkeletonBlendController {
public:
    CAnimNodeSlot m_slots[32];    // +0x000..+0x17F (32 * 0x0C = 0x180)
    int32_t m_bEnabled;           // +0x180
    int32_t m_nActiveMode;        // +0x184
    CAnimNodeSlot m_primaryList;  // +0x188..+0x193
    CAnimNodeSlot m_secondaryList;// +0x194..+0x19F
    float m_fBlendWeight;         // +0x1A0
    float m_fBlendTimer;          // +0x1A4
    int32_t m_nBlendState;        // +0x1A8
    int32_t m_nTargetState;       // +0x1AC
    float m_fBlendRate;           // +0x1B0 (4.0f)
    float m_fBlendThreshold;      // +0x1B4 (0.5f)
    CAnimNodeSlot m_overrideList; // +0x1B8..+0x1C3

    CSkeletonBlendController();
};

CSkeletonBlendController::CSkeletonBlendController() {
    m_nTargetState = 0;
    m_nBlendState = 0;
    m_fBlendWeight = 0.0f;
    m_fBlendTimer = 0.0f;
    m_bEnabled = 1;
    m_nActiveMode = 0;
    m_fBlendRate = 4.0f;
    m_fBlendThreshold = 0.5f;
}

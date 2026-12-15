// Function: je_game_004d7660
// Address:  0x004d7660 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:07:52.596Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d7660
/*
 * Notes:
 * Constructor for a minigame/stage controller class (`CMinigameStage::CMinigameStage`, vtable `0x6F1320`), inheriting from a `0x40`-byte base class (`CMinigameBase`, ctor `0x4D8030`).
 * 
 * Member Layout & Construction Sequence:
 * 1. Constructs `CMinigameBase` (SEH state 0) and installs derived vtable `0x6F1320`.
 * 2. Default-constructs an array of 6 zero-initialized 3D vectors (`m_aBoundsPoints[6]` at `+0x40..+0x88`, unrolled by MSVC into 6 three-DWORD zero stores), followed by two standalone vectors (`m_vOrigin` at `+0x88`, `m_vDirection` at `+0x9C`).
 * 3. Constructs 30 `CTrackNode` structs (`m_aNodes[30]` at `+0xAC..+0x3F4`, each `0x1C` bytes). Each `CTrackNode` contains a default-initialized `CZeroVec3` at `+0x04` and a constructor body calling `memset(this, 0, sizeof(*this))`.
 * 4. Constructs 60 `CTrackSegment` structs (`m_aSegments[60]` at `+0x3F4..+0x1F24`, each `0x74` bytes) via `__ehvec_ctor` (ctor `0x4D4560`, dtor `0x4D6DF0`, SEH state 1).
 * 5. Calls `ResetStage()` (`0x4D8120`), initializes 2D bounding-box extents (`m_fMinX`/`m_fMinY` at `+0x1F48/+0x1F4C` to `FLT_MAX`, `m_fMaxX`/`m_fMaxY` at `+0x1F50/+0x1F54` to `-FLT_MAX`), and zeroes `m_nActiveCount` (`+0x1F58`).
 * 
 * Codegen Details:
 * Inlining `CZeroVec3()` and `memset(this, 0, 28)` inside `CTrackNode()` reproduces the redundant vector zeroing before the 7-DWORD inline `memset` loop over 30 elements, matching all 93 instructions exactly.
 */

#include "je_common.h"
#include <string.h>
#include <float.h>

struct CZeroVec3 {
    float x;
    float y;
    float z;

    CZeroVec3() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct CTrackNode {
    int m_nType;
    CZeroVec3 m_vPosition;
    int m_nParam1;
    int m_nParam2;
    int m_nParam3;

    CTrackNode() {
        memset(this, 0, sizeof(*this));
    }
};

struct CTrackSegment {
    unsigned char m_pad00[0x74];

    CTrackSegment();
    ~CTrackSegment();
};

class CMinigameBase {
public:
    CMinigameBase();
    virtual ~CMinigameBase();

    unsigned char m_pad04[0x3C];
};

class CMinigameStage : public CMinigameBase {
public:
    CMinigameStage();
    virtual ~CMinigameStage();

    void ResetStage();

    CZeroVec3 m_aBoundsPoints[6];
    CZeroVec3 m_vOrigin;
    int m_nReserved94;
    int m_nReserved98;
    CZeroVec3 m_vDirection;
    int m_nReservedA8;
    CTrackNode m_aNodes[30];
    CTrackSegment m_aSegments[60];
    unsigned char m_pad1F24[0x24];
    float m_fMinX;
    float m_fMinY;
    float m_fMaxX;
    float m_fMaxY;
    int m_nActiveCount;
};

CMinigameStage::CMinigameStage() {
    ResetStage();
    m_fMinX = FLT_MAX;
    m_fMinY = FLT_MAX;
    m_fMaxX = -FLT_MAX;
    m_fMaxY = -FLT_MAX;
    m_nActiveCount = 0;
}

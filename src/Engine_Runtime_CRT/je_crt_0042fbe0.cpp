// Function: je_crt_0042fbe0
// Address:  0x0042fbe0 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:59:47.337Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042fbe0
/*
 * Notes:
 * CTileNode::CTileNode (0x0042fbe0, 172 bytes, __thiscall, 2 stack args, ret 0x8) constructs an area-grid tile node object, installing its vtable, invoking the default constructor of its embedded 16-byte resource reference, zero-initializing spatial vectors and an identity quaternion, and setting default grid coordinates and door-link indices.
 * 
 * Parameters & object layout (0xA0 bytes):
 * - nRow (uint16_t, [esp+4]): stored at m_nRow (+0x4A).
 * - nCol (uint16_t, [esp+8]): stored at m_nCol (+0x48).
 * - +0x00: vtable pointer; +0x04: int m_nFlags; +0x0C: CResRefObj m_ResRef (ctor 0x00654d20); +0x1C: int m_nState.
 * - +0x20, +0x2C: CVec3 m_vPosition, m_vRotation (zeroed).
 * - +0x38: CQuat m_qOrientation (w = 1.0f at +0x38, x/y/z = 0.0f at +0x3C..+0x44).
 * - +0x48: uint16_t m_nCol; +0x4A: uint16_t m_nRow; +0x4C: void* m_pCollisionData.
 * - +0x50, +0x5C: CVec3 m_vBoundsMin, m_vBoundsMax (zeroed).
 * - +0x68, +0x6C, +0x70: m_nLayer, m_nLightID, m_nGroupID (zeroed).
 * - +0x74..+0x8B: CVec3 m_aExtents[2] (two default-constructed 12-byte vectors).
 * - +0x8C..+0x9F: int m_aDoorLinks[5] (all initialized to 15 / 0x0F).
 * 
 * Compiler codegen:
 * - MSVC 7.1 unrolls the 2-element CVec3 m_aExtents[2] constructor loop into direct zero stores for element 0 followed by `lea ecx, [esi+0x74]; mov [ecx+0xc..0x14], eax; add ecx, 0xc`.
 * - Placing m_nCol/m_nRow assignments at the start of the body with explicit m_aDoorLinks[0..4] = 15 reproduces the exact early `mov dx, [esp+0x8]` and `mov cx, [esp+0xc]` scheduling and trailing word stores.
 */

#include "je_common.h"

struct CResRefObj {
    char m_resRef[16];
    CResRefObj();
};

struct CVec3 {
    float x;
    float y;
    float z;

    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuat {
    float w;
    float x;
    float y;
    float z;

    CQuat() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CTileNode {
    virtual void V00();           // +0x00
    int m_nFlags;                 // +0x04
    uint8_t m_pad08[0x04];
    CResRefObj m_ResRef;          // +0x0C (0x10 bytes)
    int m_nState;                 // +0x1C
    CVec3 m_vPosition;            // +0x20
    CVec3 m_vRotation;            // +0x2C
    CQuat m_qOrientation;         // +0x38
    uint16_t m_nCol;              // +0x48
    uint16_t m_nRow;              // +0x4A
    void* m_pCollisionData;       // +0x4C
    CVec3 m_vBoundsMin;           // +0x50
    CVec3 m_vBoundsMax;           // +0x5C
    int m_nLayer;                 // +0x68
    int m_nLightID;               // +0x6C
    int m_nGroupID;               // +0x70
    CVec3 m_aExtents[2];          // +0x74..+0x8B
    int m_aDoorLinks[5];          // +0x8C..+0x9F

    CTileNode(uint16_t nRow, uint16_t nCol);
};

CTileNode::CTileNode(uint16_t nRow, uint16_t nCol) {
    m_nCol = nCol;
    m_nRow = nRow;
    m_nLayer = 0;
    m_nFlags = 0;
    m_nState = 0;
    m_nLightID = 0;
    m_nGroupID = 0;
    m_pCollisionData = 0;
    m_aDoorLinks[0] = 15;
    m_aDoorLinks[1] = 15;
    m_aDoorLinks[2] = 15;
    m_aDoorLinks[3] = 15;
    m_aDoorLinks[4] = 15;
}

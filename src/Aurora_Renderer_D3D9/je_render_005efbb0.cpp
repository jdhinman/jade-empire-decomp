// Function: je_render_005efbb0
// Address:  0x005efbb0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:12:00.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005efbb0
/*
 * Notes:
 * Aurora Engine raycast/collision query initializer (`CAABBHitInfo::Init`) in `Aurora_Renderer_D3D9.cpp` (108 bytes, `__thiscall`, taking two integer configuration parameters `nArg0` stored at `+0x00` and `nArg1` stored at `+0x58`). Sets default query filtering flags across `+0xa0..+0xa9` (enabling `+0xa2`, `+0xa6`, and `+0xa7` to `1`, including the walkable/mesh-filter bit `+0xa7` checked at the top of `0x005a4040` and `0x005a4670`, while clearing the remaining seven flags and `+0x50`/`+0x9c` to `0`).
 * 
 * Invokes `CAABBHitInfo::Reset()` (`0x005efb10`) to safely clear any existing mesh-node weak reference and reset hit vectors/face index, then zeroes `+0x24` and `+0x48`. Called by collision setup routines (`0x0059ecf0`, `0x005acbb0`, `0x005efc20`, `0x005f1110`). Modding note: `+0xa7` defaults to `1` here, which instructs AABB traversers to test standard collision geometry unless explicitly cleared before issuing a query.
 */

struct CAABBHitInfo {
    int m_nField00;
    unsigned char m_pad04[0x20];
    int m_nField24;
    unsigned char m_pad28[0x20];
    int m_nField48;
    int m_nField4c;
    int m_nField50;
    int m_nField54;
    int m_nField58;
    unsigned char m_pad5c[0x40];
    int m_nField9c;
    unsigned char m_bFlagA0;
    unsigned char m_bFlagA1;
    unsigned char m_bFlagA2;
    unsigned char m_bFlagA3;
    unsigned char m_bFlagA4;
    unsigned char m_bFlagA5;
    unsigned char m_bFlagA6;
    unsigned char m_bFlagA7;
    unsigned char m_bFlagA8;
    unsigned char m_bFlagA9;

    void Reset();
    void Init(int nArg0, int nArg1);
};

void CAABBHitInfo::Init(int nArg0, int nArg1)
{
    m_nField00 = nArg0;
    m_nField58 = nArg1;
    m_nField50 = 0;
    m_nField9c = 0;
    m_bFlagA0 = 0;
    m_bFlagA1 = 0;
    m_bFlagA2 = 1;
    m_bFlagA3 = 0;
    m_bFlagA4 = 0;
    m_bFlagA5 = 0;
    m_bFlagA7 = 1;
    m_bFlagA6 = 1;
    m_bFlagA8 = 0;
    m_bFlagA9 = 0;
    Reset();
    m_nField24 = 0;
    m_nField48 = 0;
}

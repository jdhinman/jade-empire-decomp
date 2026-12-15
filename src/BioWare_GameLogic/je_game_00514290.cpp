// Function: je_game_00514290
// Address:  0x00514290 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:35:45.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00514290
/*
 * Notes:
 * CGuiWorldMap::OnMapPointDeselect (0x00514290, 75 bytes, BioWare_GameLogic.cpp) is the world/area map UI callback that restores the unselected icon texture on the currently active map point marker. It is the direct counterpart to the adjacent callback at 0x00514240, which applies the "mapselect" texture when a map point is highlighted.
 * 
 * Parameters and ABI:
 * - __thiscall on CGuiWorldMap (this in ECX, 8 bytes of stack arguments cleaned by ret 0x8).
 * - nControlId ([esp+0x4]): unused UI callback control identifier.
 * - nTrigger ([esp+0x8]): signed integer activation flag; if nTrigger <= 0, the method returns immediately without touching any map point state.
 * 
 * Struct layout and offsets:
 * - CGuiWorldMap+0x7e2 (short m_nSelectedMapPoint): signed 16-bit index of the currently selected map point, sign-extended to 32 bits (movsx esi, WORD PTR [edi+0x7e2]). A negative value (< 0) indicates no active selection and causes an early return.
 * - CGuiWorldMap+0x918 (CGuiMapIcon m_aMapPoints[]): contiguous array of map point icon widgets, each 0x98 (152) bytes wide.
 * 
 * Algorithm and side effects:
 * - When nTrigger > 0 and m_nSelectedMapPoint >= 0, constructs a 16-byte stack CResRef initialized from the literal "mappoint" via CResRef::CResRef(const char*) (0x00656c00), then invokes CGuiMapIcon::SetTexture(const CResRef&, int bForce) (0x005271c0) on &m_aMapPoints[m_nSelectedMapPoint] with bForce = 0 so redundant texture reloads are skipped.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 (/O2) computes the 152-byte array stride as ((index * 5) * 4 - index) * 8 using lea/add/sub/lea without an imul instruction.
 * - Representing the 16-byte resource reference storage as four 32-bit words (uint32_t[4]) matches the exact 0x10-byte stack frame without triggering VC7.1 /GS char-buffer security cookie emission.
 */

#include "je_common.h"

struct CMapResRef {
    uint32_t m_nData[4];
    CMapResRef(const char* szName);
};

class CGuiMapIcon {
public:
    unsigned char m_pad00[0x98];
    void SetTexture(const CMapResRef& resRef, int bForce);
};

class CGuiWorldMap {
public:
    unsigned char m_pad000[0x7e2];
    short m_nSelectedMapPoint;
    unsigned char m_pad7e4[0x918 - 0x7e4];
    CGuiMapIcon m_aMapPoints[16];

    void OnMapPointDeselect(int nControlId, int nTrigger);
};

void CGuiWorldMap::OnMapPointDeselect(int nControlId, int nTrigger) {
    (void)nControlId;
    if (nTrigger > 0) {
        int nIndex = m_nSelectedMapPoint;
        if (nIndex >= 0) {
            CMapResRef resRef("mappoint");
            m_aMapPoints[nIndex].SetTexture(resRef, 0);
        }
    }
}

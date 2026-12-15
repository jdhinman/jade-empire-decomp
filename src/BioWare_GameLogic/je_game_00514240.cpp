// Function: je_game_00514240
// Address:  0x00514240 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:37:00.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00514240
/*
 * Notes:
 * CGuiWorldMap::OnSelectNode(int32_t nControlId, int32_t nState) updates the visual icon/texture of the currently selected world-map location node to `"mapselect"` when activated (BioWare_GameLogic.cpp, VA 0x00514240, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGuiWorldMap` UI panel instance:
 *   - `+0x7e2` (`int16_t m_nSelectedNode`): signed 16-bit index of the currently highlighted world-map node (`< 0` means no selection).
 *   - `+0x918` (`CGuiMapNode m_aMapNodes[]`): fixed array of 152-byte (`0x98`) map-node UI widgets, each supporting `SetTexture(const CExoResRef&, int32_t)` (VA 0x005271c0).
 * - `nControlId` (`[esp+0x4]`, unused): UI control identifier passed by the event dispatcher.
 * - `nState` (`[esp+0x8]`, `int32_t`): activation/press state; the handler only runs when `nState > 0`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `nState > 0`; if `<= 0`, returns immediately.
 * 2. Sign-extends `m_nSelectedNode` (`+0x7e2`) into `esi`; if negative, skips the update.
 * 3. Constructs a 16-byte stack `CExoResRef` initialized from `"mapselect"` via `CExoResRef::CExoResRef(const char*)` (VA 0x00656c00).
 * 4. Computes `&m_aMapNodes[nIndex]` (`this + 0x918 + nIndex * 0x98`) and calls `SetTexture(resRef, 0)` (VA 0x005271c0) to apply the selection texture without forcing a reload if already set.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` multiplies `nIndex` by 152 (`0x98`) using `lea ecx, [esi+esi*4]; add ecx, ecx; add ecx, ecx; sub ecx, esi; lea ecx, [edi+ecx*8+0x918]` (`(20 - 1) * 8 = 152`). Representing the 16-byte `CExoResRef` storage as `uint32_t[4]` suppresses `/GS` cookie emission, matching the 0x10-byte frame and all 25 instructions verbatim.
 */

#include "je_common.h"

struct CExoResRef {
    uint32_t m_nData[4];

    CExoResRef(const char* sName);
};

class CGuiMapNode {
public:
    unsigned char m_data[0x98];

    void SetTexture(const CExoResRef& resRef, int32_t bForce);
};

class CGuiWorldMap {
public:
    unsigned char m_pad000[0x7e2];
    int16_t m_nSelectedNode;
    unsigned char m_pad7e4[0x134];
    CGuiMapNode m_aMapNodes[16];

    void OnSelectNode(int32_t nControlId, int32_t nState);
};

void CGuiWorldMap::OnSelectNode(int32_t nControlId, int32_t nState) {
    (void)nControlId;
    if (nState > 0) {
        int32_t nIndex = m_nSelectedNode;
        if (nIndex >= 0) {
            CExoResRef resRef("mapselect");
            m_aMapNodes[nIndex].SetTexture(resRef, 0);
        }
    }
}

// Function: je_game_00453bb0
// Address:  0x00453bb0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:15:02.711Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453bb0
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Area Visibility & Collision Layer Evaluation (BioWare_GameLogic.cpp).
 * Role: CVisibilityLayerSet::EvaluateLayerMask(void* pArg1, void* pArg2) activates each layer in the set (up to 32 layers) and invokes virtual TestOverlap(pArg1, pArg2) (+0xd8) on every layer, returning a 32-bit bitmask of layers whose overlap test succeeded.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CVisibilityLayerSet*.
 *   - +0x14: CVisibilityLayer** m_ppLayers (array of layer pointers).
 *   - +0x18: int m_nNumLayers (layer count, clamped implicitly by 32-bit bitmask width).
 * - CVisibilityLayer: SetActiveFlag(int) at 0x5e1610; vtable +0xd8 (index 54) implements virtual bool TestOverlap(void* pArg1, void* pArg2).
 * - pArg1, pArg2: spatial query arguments forwarded to TestOverlap().
 * 
 * Algorithm & Side Effects:
 * 1. Computes initial active bitmask `nMask = 0xffffffffu >> (32 - m_nNumLayers)`, initializes `nResult = 0` and `nIndex = 0`.
 * 2. Loops while `nMask != 0 && nIndex < m_nNumLayers`:
 *    - If `nMask & 1` is set, calls `m_ppLayers[nIndex]->SetActiveFlag(1)` and `m_ppLayers[nIndex]->TestOverlap(pArg1, pArg2)`.
 *    - If TestOverlap returns true, sets bit `(1u << nIndex)` in `nResult`.
 *    - Increments `nIndex` and shifts `nMask >>= 1`.
 * 3. Returns `nResult`.
 * 
 * Edge Cases & Modding Notes:
 * - Note that when m_nNumLayers == 0, x86 `shr ebx, 32` wraps shift count modulo 32 (leaving nMask = 0xffffffff), and the `nIndex < m_nNumLayers` guard immediately terminates the loop with 0.
 * - Compiler codegen: matches all 47 instructions verbatim, spilling nResult into the push ecx slot while keeping nMask in EBX, nIndex in ESI, this in EDI, and pArg2 in EBP.
 */

class CVisibilityLayer {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad30() = 0; virtual void Pad31() = 0;
    virtual void Pad32() = 0; virtual void Pad33() = 0; virtual void Pad34() = 0; virtual void Pad35() = 0;
    virtual void Pad36() = 0; virtual void Pad37() = 0; virtual void Pad38() = 0; virtual void Pad39() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0; virtual void Pad43() = 0;
    virtual void Pad44() = 0; virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0;
    virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad50() = 0; virtual void Pad51() = 0;
    virtual void Pad52() = 0; virtual void Pad53() = 0;
    virtual bool TestOverlap(void* pArg1, void* pArg2) = 0;

    void SetActiveFlag(int bActive);
};

class CVisibilityLayerSet {
public:
    unsigned char m_pad00[0x14];
    CVisibilityLayer** m_ppLayers;
    int m_nNumLayers;

    unsigned int EvaluateLayerMask(void* pArg1, void* pArg2);
};

unsigned int CVisibilityLayerSet::EvaluateLayerMask(void* pArg1, void* pArg2) {
    unsigned int nMask = 0xffffffffu >> (32 - m_nNumLayers);
    unsigned int nResult = 0;
    int nIndex = 0;

    while (nMask != 0 && nIndex < m_nNumLayers) {
        if ((nMask & 1) != 0) {
            m_ppLayers[nIndex]->SetActiveFlag(1);
            if (m_ppLayers[nIndex]->TestOverlap(pArg1, pArg2)) {
                nResult |= (1u << nIndex);
            }
        }
        ++nIndex;
        nMask >>= 1;
    }
    return nResult;
}

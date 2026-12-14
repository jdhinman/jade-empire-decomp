// Function: je_crt_0058c3d0
// Address:  0x0058c3d0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:12:10.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c3d0
/*
 * Notes:
 * Subsystem & Role:
 * GUI event callback (`CWorldMapPanel::OnMapSelectionEvent`) for the Jade Empire world map travel screen (`j96_map_travel`, `MAINSELECT`), handling map selection events and forwarding target coordinates to `CWorldMapPanel::SelectMapLocation` (`0x0058bfd0`).
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, two 4-byte stack parameters cleaned via `ret 0x8`):
 * - `pSender` (`[esp+0x4]`): unused event sender pointer.
 * - `pCoord` (`[esp+0x8]`): pointer to a two-dword coordinate/selection payload (`SWorldMapCoord` with `m_nX` at `+0x0` and `m_nY` at `+0x4`).
 * - `this + 0x16e4` (`m_bInputLocked`): 1-byte boolean guard flag preventing selection changes while travel or UI input is locked.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bInputLocked` (`cmp BYTE PTR [ecx+0x16e4], 0x0`). If non-zero, immediately returns without side effects.
 * 2. Loads `pCoord` from `[esp+0x8]`, extracts `pCoord->m_nY` (`+0x4`) into `EDX` and `pCoord->m_nX` (`+0x0`) into `EAX`.
 * 3. Pushes `1`, `m_nY`, and `m_nX` and invokes `this->SelectMapLocation(m_nX, m_nY, 1)` (`0x0058bfd0`) with `this` preserved in `ECX`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the single guard branch and direct member call emit a frameless 10-instruction, 30-byte function with `ret 0x8` and zero stack delta.
 */

struct SWorldMapCoord {
    int m_nX;
    int m_nY;
};

class CWorldMapPanel {
public:
    unsigned char m_pad00[0x16e4];
    unsigned char m_bInputLocked;

    void SelectMapLocation(int nX, int nY, int bPlaySound);
    void OnMapSelectionEvent(void* pSender, const SWorldMapCoord* pCoord);
};

void CWorldMapPanel::OnMapSelectionEvent(void* pSender, const SWorldMapCoord* pCoord) {
    (void)pSender;
    if (!m_bInputLocked) {
        SelectMapLocation(pCoord->m_nX, pCoord->m_nY, 1);
    }
}

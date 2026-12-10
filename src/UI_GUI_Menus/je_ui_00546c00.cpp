// Function: je_ui_00546c00
// Address:  0x00546c00 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:07:49.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546c00
/*
 * Notes:
 * CGuiInventoryGrid::OnGridConfirmEvent (VA 0x00546c00, 123 B, UI_GUI_Menus.cpp / GUI grid widget event handler) commits a pending dragged grid slot transfer when a primary or alternate confirmation event is received, forwards selection handling, sets the grid state to 5, and refreshes the grid display.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiInventoryGrid* containing:
 *   - +0x05f2: m_nCurRow (int16 currently selected row, sign-extended via movsx)
 *   - +0x34bc: m_nCurCol (int32 currently selected column)
 *   - +0x34c0: m_aGridSlots (int32 3-column-per-row slot table; cleared at [prevRow*3 + prevCol] and written at [curRow*3 + curCol + 1])
 *   - +0x6760: m_nPrevRow (int32 source row, -1 if no active drag)
 *   - +0x6764: m_nPrevCol (int32 source column)
 *   - +0x6768: m_nDraggedItem (int32 dragged item ID, -1 if none)
 *   - +0x6778: m_nGridState (int32 state machine value, set to 5)
 * - nControlId (int, [esp+0x4]): source control identifier forwarded to HandleGridSelection.
 * - pEvent (const void*, [esp+0x8]): event token compared against sentinel 1 and global marker address 0x75b528.
 * 
 * Algorithm & Side Effects:
 * 1. Guards on pEvent == (void*)1 || pEvent == &g_altConfirmEventMarker (0x75b528).
 * 2. If both m_nPrevRow != -1 and m_nDraggedItem != -1, clears the source slot at +0x34c0 + 4*(m_nPrevRow*3 + m_nPrevCol) to 0 and writes m_nDraggedItem into the destination slot at +0x34c4 + 4*(m_nCurRow*3 + m_nCurCol).
 * 3. Calls HandleGridSelection(nControlId, pEvent) (VA 0x00546230), sets m_nGridState = 5, and calls RefreshGridDisplay() (VA 0x00545c10).
 * 
 * Modding & Codegen Notes:
 * The 3-column stride (`lea reg, [reg + reg*2]`) reflects a 3-column menu grid layout. Comparing pEvent against the address of an external global reproduces the immediate `cmp edx, 0x75b528` without a memory dereference.
 */

extern int g_altConfirmEventMarker;

class CGuiInventoryGrid {
public:
    unsigned char m_pad00[0x5f2];
    short m_nCurRow;                  // +0x5f2
    unsigned char m_pad5f4[0x2ec8];
    int m_nCurCol;                    // +0x34bc
    struct SGridRow {
        int m_aCols[3];
    };
    SGridRow m_aRows[1080];           // +0x34c0
    int m_nPrevRow;                   // +0x6760
    int m_nPrevCol;                   // +0x6764
    int m_nDraggedItem;               // +0x6768
    unsigned char m_pad676c[0xc];
    int m_nGridState;                 // +0x6778

    void HandleGridSelection(int nControlId, const void* pEvent);
    void RefreshGridDisplay();
    void OnGridConfirmEvent(int nControlId, const void* pEvent);
};

void CGuiInventoryGrid::OnGridConfirmEvent(int nControlId, const void* pEvent) {
    if (pEvent == (const void*)1 || pEvent == (const void*)&g_altConfirmEventMarker) {
        if (m_nPrevRow != -1 && m_nDraggedItem != -1) {
            int nRow = m_nCurRow;
            m_aRows[m_nPrevRow].m_aCols[m_nPrevCol] = 0;
            m_aRows[nRow].m_aCols[m_nCurCol + 1] = m_nDraggedItem;
        }
        HandleGridSelection(nControlId, pEvent);
        m_nGridState = 5;
        RefreshGridDisplay();
    }
}

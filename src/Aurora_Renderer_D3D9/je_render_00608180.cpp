// Function: je_render_00608180
// Address:  0x00608180 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:20:06.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608180
/*
 * Notes:
 * Queries metadata for the highest-priority active animation layer in the Aurora animation controller stack and returns that CAurAnimLayer pointer (CAurAnimController::GetTopActiveLayerInfo, __thiscall, 5 output pointer parameters, returns CAurAnimLayer* or NULL). Scans the active layer pointer array m_pLayers (+0x268) in reverse from m_nLayerCount (+0x26c) - 1 down to 0. If a layer has flag bits 0x28 set in m_nFlags (+0x14), traversal stops immediately without accepting that layer. Otherwise pSelected is updated to the current layer, and traversal stops as soon as a non-additive/non-overlay layer (m_nLayerKind at +0x30 != 3) is found; kind-3 layers allow walking further down while keeping the last valid candidate. If a layer was selected, five output fields are written: *pOutName = pOwner->m_szOwnerName (+0x8), *pOutLoopParam = m_nLoopParam (+0x1c), *pOutOwnerParam = pOwner->m_nOwnerParam (+0x50), *pOutFlags = m_nFlags (+0x14), and *pOutStartTime = m_nStartTime (+0x10). Edge cases: if no valid layer exists, none of the output pointers are modified. Compiler notes: MSVC 7.1 tracks the reverse array pointer in esi (decrementing by 4) alongside the index edx.
 */

struct CAurAnimOwner {
    int m_nPad00[2];
    char m_szOwnerName[64];
    int m_nPad48[2];
    int m_nOwnerParam;
};

struct CAurAnimLayer {
    int m_nPad00[3];
    CAurAnimOwner* m_pOwner;
    int m_nStartTime;
    int m_nFlags;
    int m_nPad18;
    int m_nLoopParam;
    int m_nPad20[4];
    int m_nLayerKind;
};

class CAurAnimController {
public:
    int m_nPad00[154];
    CAurAnimLayer** m_pLayers;
    int m_nLayerCount;

    CAurAnimLayer* GetTopActiveLayerInfo(char** pOutName, int* pOutLoopParam, int* pOutOwnerParam, int* pOutFlags, int* pOutStartTime);
};

CAurAnimLayer* CAurAnimController::GetTopActiveLayerInfo(char** pOutName, int* pOutLoopParam, int* pOutOwnerParam, int* pOutFlags, int* pOutStartTime) {
    CAurAnimLayer* pSelected = 0;
    for (int nIndex = m_nLayerCount - 1; nIndex >= 0; --nIndex) {
        CAurAnimLayer* pLayer = m_pLayers[nIndex];
        if ((pLayer->m_nFlags & 0x28) != 0) {
            break;
        }
        pSelected = pLayer;
        if (pLayer->m_nLayerKind != 3) {
            break;
        }
    }
    if (pSelected != 0) {
        *pOutName = pSelected->m_pOwner->m_szOwnerName;
        *pOutLoopParam = pSelected->m_nLoopParam;
        *pOutOwnerParam = pSelected->m_pOwner->m_nOwnerParam;
        *pOutFlags = pSelected->m_nFlags;
        *pOutStartTime = pSelected->m_nStartTime;
    }
    return pSelected;
}

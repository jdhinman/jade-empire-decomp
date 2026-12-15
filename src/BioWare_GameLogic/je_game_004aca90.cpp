// Function: je_game_004aca90
// Address:  0x004aca90 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:25:34.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004aca90
/*
 * Notes:
 * `CGameSlotContainer::AddItem(CGameSlotItem* pItem)` (`BioWare_GameLogic.cpp`, 144 B, `__thiscall`, `ret 0x4`). Assigns a game item pointer into an available slot of a 6-slot container (5 regular slots at `+0x08..+0x1B` plus a dedicated fallback slot 5 at `+0x1C`) and registers the container's owner ID on the item.
 * 
 * Struct layout & parameters:
 * - `this + 0x08 .. +0x1B`: `CGameSlotItem* m_apSlots[5]` (regular item slots 0..4).
 * - `this + 0x1C`: `m_apSlots[5]` (fallback slot used when `pItem` is null or `pItem->GetItemType() != 1`).
 * - `this + 0x38`: `int m_nOwnerId` passed as the first argument to `CGameSlotItem::SetSlotOwner(m_nOwnerId, -1)` (`0x4e4940`).
 * 
 * Algorithm & edge cases:
 * - First scans slots `0..4` via `HasEmptySlot()`; if all five regular slots are non-null, returns early without reading `pItem` or saving `edi`.
 * - Otherwise checks `pItem && pItem->GetItemType() == 1` (`0x5a07e0`). If true, scans slots `0..4` for the first null entry and stores `pItem` there. If false, stores `pItem` into fallback slot `m_apSlots[5]` (`+0x1C`).
 * - Always calls `pItem->SetSlotOwner(m_nOwnerId, -1)` before returning on all three non-full paths.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 (`/G7`) shrink-wraps `push edi` after the `HasEmptySlot()` early return, keeps `&m_apSlots[0]` in `esi` and `pItem` in `edi`, and tail-duplicates the single shared `SetSlotOwner` epilogue across all three paths using `eax` for `m_nOwnerId`. Indexing the fallback slot via `int nSlot = 5; m_apSlots[nSlot] = pItem;` preserves `mov [ebx+0x1c], edi` before `mov eax, [ebx+0x38]`.
 */

class CGameSlotItem {
public:
    int GetItemType();
    void SetSlotOwner(int nOwnerId, int nSlotIndex);
};

class CGameSlotContainer {
public:
    int m_nPad00[2];                // +0x00..+0x07
    CGameSlotItem* m_apSlots[6];    // +0x08..+0x1F (slots 0..4 normal, slot 5 fallback)
    int m_nPad20[6];                // +0x20..+0x37
    int m_nOwnerId;                 // +0x38

    bool HasEmptySlot() const {
        for (int i = 0; i < 5; ++i) {
            if (m_apSlots[i] == 0) {
                return true;
            }
        }
        return false;
    }

    void AddItem(CGameSlotItem* pItem);
};

void CGameSlotContainer::AddItem(CGameSlotItem* pItem) {
    if (!HasEmptySlot()) {
        return;
    }

    int nSlot = 5;
    if (pItem && pItem->GetItemType() == 1) {
        for (int i = 0; i < 5; ++i) {
            if (m_apSlots[i] == 0) {
                nSlot = i;
                m_apSlots[nSlot] = pItem;
                break;
            }
        }
    } else {
        m_apSlots[nSlot] = pItem;
    }

    pItem->SetSlotOwner(m_nOwnerId, -1);
}

// Function: je_crt_0054bec0
// Address:  0x0054bec0 (417 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:35.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054bec0
/*
 * Notes:
 * Purpose: Member callback (`__thiscall`, 2 stack args, `ret 0x8`, second arg unused) on a UI panel class (`UIPanel`) that plays contextual UI audio/feedback cues when a control is selected or focused, then queries the global resource database to update a display value.
 * 
 * Struct Offsets & Layout:
 * - `UIPanel+0x28`: `SoundManager* m_soundMgr` (vtable slot 0 returns a playable handle invoked via `je_crt_00560520`).
 * - `UIPanel+0x2c4`: `ItemList m_itemList` (`je_crt_0054bd00` retrieves `ListItem*`, whose `+0x4c` field is passed to the control's sub-checker).
 * - `UIPanel+0x2d0`: `ControlList m_controlList` (`+0x00` signed `int count`, `+0x08` `UIControl* first`, `je_crt_005145e0` for indexed access `idx >= 1`).
 * - `UIPanel+0x834`, `+0xaf8`, `+0xdbc`: Three consecutive embedded `UIControl` buttons of size `0x2c4` (`m_btnA`, `m_btnB`, `m_btnC`), followed at `+0x1080` by `StateData* m_state` (`+0x10` signed `int32_t value`).
 * - `UIControl`: vtable slot 16 (`+0x40`) checks interactivity, vtable slot 18 (`+0x48`) returns `InfoOuter*` (`+0x4c` -> `InfoInner*`, `+0x18` -> `uint32_t resId`), and `+0x130` holds the checker subobject (`je_res_00654f80`).
 * 
 * Cue IDs & Control Flow:
 * - `m_btnA` plays `0x1fc36` when `m_state != 0 && m_state->value >= 0`, otherwise `0x1fc37`; `m_btnB` plays `0x1fc0b`; `m_btnC` plays `0x1fc38`.
 * - Other interactive controls check `m_controlList`: if `count <= 0`, an assertion is logged via `g_assertRoot->logger->Report(0x72b, file, 0)` (`je_res_006531f0`, line 1835). Matching `first` plays `0x11ddb`; otherwise indices `1..count-1` are scanned and a match checks `itemCtrl->checker.Check(itemVal)` to play `0x1fc39` (true) or `0x1fc3a` (false).
 * - Finally, if `ctrl`, `ctrl->GetInfo()`, and `outer->inner` are non-null, `g_resRoot->manager->GetDatabase()` (`je_crt_004404f0`) looks up `(resId, 2, &outVal)` (`je_res_00658500`) and passes `ok ? outVal : 0` to `SetDisplayValue` (`je_ui_0054ba50`).
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 `/O2 /Oy`):
 * - The dead `ctrl` stack slot (`[esp+0x10]` after `pop edi`) is automatically reused by the compiler for the address-taken local `outVal`, avoiding any stack allocation (`sub esp`).
 * - Binding `ControlList& list = m_controlList` keeps `edi` as `&m_controlList` so `list.first` emits `[edi+0x8]` rather than `[ebx+0x2d8]`.
 * - Staging `itemVal` and `itemCtrl` in locals causes `ebp` to hold `itemVal` across `GetAt(idx)`, triggering the `mov ebp, [esp+0x14]` reload and preventing tail-merge of the `0x11ddb` `Play()` call.
 * - Staging `resId = inner->resId` before `GetDatabase()` keeps `inner` in `eax` and saves `resId` in `esi`, while `ok ? outVal : 0` lowers to `neg eax; sbb eax, eax; and eax, [esp+0x10]`.
 * 
 * Edge Cases:
 * - Null `m_state` or negative `m_state->value` falls back to `0x1fc37`; null `ctrl`, `outer`, or `inner` safely skips `SetDisplayValue`; a failed lookup passes `0` without reading uninitialized `outVal`.
 */

#include "je_common.h"

struct SoundHandle {
    void Play();
};

struct SoundManager {
    virtual SoundHandle* GetSound(uint32_t id);
};

struct AssertLogger {
    void Report(int line, const char* file, int flags);
};

struct AssertRoot {
    uint8_t pad_00[0x8];
    AssertLogger* logger;
};

extern AssertRoot* g_assertRoot;
extern const char g_assertFile[];

struct SubChecker {
    int Check(uint32_t val);
};

struct InfoInner {
    uint8_t pad_00[0x18];
    uint32_t resId;
};

struct InfoOuter {
    uint8_t pad_00[0x4c];
    InfoInner* inner;
};

struct UIControl {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual int IsInteractive();
    virtual void vfn44();
    virtual InfoOuter* GetInfo();

    uint8_t pad_04[0x12c];
    SubChecker checker;
    uint8_t pad_131[0x193];
};

struct ListItem {
    uint8_t pad_00[0x4c];
    uint32_t value;
};

struct ItemList {
    uint8_t pad_00[0xc];
    ListItem* GetAt(int index);
};

struct ControlList {
    int count;
    int pad_04;
    UIControl* first;

    UIControl* GetAt(int index);
};

struct StateData {
    uint8_t pad_00[0x10];
    int32_t value;
};

struct ResDatabase {
    int Lookup(uint32_t id, int kind, uint32_t* outVal);
};

struct ResManager {
    ResDatabase* GetDatabase();
};

struct ResRoot {
    ResManager* manager;
};

extern ResRoot* g_resRoot;

class UIPanel {
public:
    uint8_t pad_00[0x28];
    SoundManager* m_soundMgr;
    uint8_t pad_2c[0x298];
    ItemList m_itemList;
    ControlList m_controlList;
    uint8_t pad_2dc[0x558];
    UIControl m_btnA;
    UIControl m_btnB;
    UIControl m_btnC;
    StateData* m_state;

    void SetDisplayValue(uint32_t val);
    void sub_0054bec0(UIControl* ctrl, int unused);
};

void UIPanel::sub_0054bec0(UIControl* ctrl, int unused) {
    if (ctrl == &m_btnA) {
        if (m_state != 0 && m_state->value >= 0) {
            m_soundMgr->GetSound(0x1fc36)->Play();
        } else {
            m_soundMgr->GetSound(0x1fc37)->Play();
        }
    } else if (ctrl == &m_btnB) {
        m_soundMgr->GetSound(0x1fc0b)->Play();
    } else if (ctrl == &m_btnC) {
        m_soundMgr->GetSound(0x1fc38)->Play();
    } else if (ctrl->IsInteractive()) {
        ControlList& list = m_controlList;
        if (list.count <= 0) {
            g_assertRoot->logger->Report(0x72b, g_assertFile, 0);
        }
        if (ctrl == list.first) {
            m_soundMgr->GetSound(0x11ddb)->Play();
        } else {
            int idx;
            for (idx = 1; idx < list.count; ++idx) {
                if (ctrl == list.GetAt(idx)) {
                    break;
                }
            }
            if (idx < list.count) {
                uint32_t itemVal = m_itemList.GetAt(idx)->value;
                UIControl* itemCtrl = list.GetAt(idx);
                if (itemCtrl->checker.Check(itemVal)) {
                    m_soundMgr->GetSound(0x1fc39)->Play();
                } else {
                    m_soundMgr->GetSound(0x1fc3a)->Play();
                }
            }
        }
    }

    if (ctrl != 0) {
        InfoOuter* outer = ctrl->GetInfo();
        if (outer != 0) {
            InfoInner* inner = outer->inner;
            if (inner != 0) {
                uint32_t resId = inner->resId;
                uint32_t outVal;
                ResDatabase* db = g_resRoot->manager->GetDatabase();
                SetDisplayValue(db->Lookup(resId, 2, &outVal) ? outVal : 0);
            }
        }
    }
}

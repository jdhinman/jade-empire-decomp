// Function: je_crt_0055c1c0
// Address:  0x0055c1c0 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:47.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c1c0
/*
 * Notes:
 * Subsystem: GUI Item Selection & Object Component Refresh (`CGuiItemScreen`, `CGuiListSource`, `CGameObject`).
 * 
 * Role: `CGuiItemScreen::OnSelectItem(CGuiListSource* pSource, int nEvent)` (`__thiscall`, 2 stack parameters) highlights the currently selected item's label in gold (`RGB(0.75f, 0.61f, 0.13f)`), looks up the target game object via `m_oidTarget`, and triggers `MarkDirty()` and `RefreshDisplay()` on the corresponding item component.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `ebx`): Item screen instance; `CObjectID m_oidTarget` at `+0xa04`.
 * - `pSource` (`[esp+0x18]`, cached in `esi`): List source with virtual `GetSelectedItem()` at vtable `+0x44` (slot 17).
 * - `CGuiSlotItem`: `CGuiTextElement m_Label` at `+0x1b8` (`SetColor(const CColor3f&)` at `0x5276a0`), `int m_nItemID` at `+0x2b4`.
 * - `g_pApp` (`0x76c924`) -> `GetGame()` (`+0xa0`): `CGameManager::GetObjectByID(const CObjectID&)` (`0x461950`).
 * - `CGameObject`: virtual `GetComponent(int)` at vtable `+0x7c` (slot 31), returning `CItemComponent*` (`MarkDirty()` at `0x4da370`, `RefreshDisplay()` at `0x4da380`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `pItem = pSource->GetSelectedItem()`; returns immediately if null.
 * 2. Constructs `CColor3f(0.75f, 0.61f, 0.13f)` in the `0xc`-byte local frame and calls `pItem->m_Label.SetColor(...)`.
 * 3. Re-fetches `nItemID = pSource->GetSelectedItem()->m_nItemID` (`edi`), copies `oid = m_oidTarget`, and calls `pObj = g_pApp->GetGame()->GetObjectByID(oid)`.
 * 4. If `pObj` is non-null, invokes `pObj->GetComponent(nItemID)->MarkDirty()` and `pObj->GetComponent(nItemID)->RefreshDisplay()`.
 * 
 * Compiler Codegen Notes:
 * Inlining `g_pApp->GetGame()` loads `g_pApp` into `ecx` before forming `lea edx, [esp+0x1c]` (reusing the dead `pSource` parameter slot for `oid`), matching all 49 instructions and register assignments identically.
 */

struct CColor3f {
    float r;
    float g;
    float b;

    CColor3f(float fr, float fg, float fb) : r(fr), g(fg), b(fb) {}
};

struct CGuiTextElement {
    int m_nDummy;
    void SetColor(const CColor3f& color);
};

struct CGuiSlotItem {
    unsigned char m_pad00[0x1b8];
    CGuiTextElement m_Label;
    unsigned char m_pad1BC[0xf8];
    int m_nItemID;
};

struct CGuiListSource {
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
    virtual void vfn40();
    virtual CGuiSlotItem* GetSelectedItem();
};

struct CObjectID {
    unsigned int m_nID;
};

struct CItemComponent {
    void MarkDirty();
    void RefreshDisplay();
};

struct CGameObject {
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
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void vfn4c();
    virtual void vfn50();
    virtual void vfn54();
    virtual void vfn58();
    virtual void vfn5c();
    virtual void vfn60();
    virtual void vfn64();
    virtual void vfn68();
    virtual void vfn6c();
    virtual void vfn70();
    virtual void vfn74();
    virtual void vfn78();
    virtual CItemComponent* GetComponent(int nItemID);
};

struct CGameManager {
    CGameObject* GetObjectByID(const CObjectID& oid);
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CGameManager* m_pGame;

    CGameManager* GetGame() { return m_pGame; }
};

extern CClientApp* g_pApp;

class CGuiItemScreen {
public:
    unsigned char m_pad00[0xa04];
    CObjectID m_oidTarget;

    void OnSelectItem(CGuiListSource* pSource, int nEvent);
};

void CGuiItemScreen::OnSelectItem(CGuiListSource* pSource, int nEvent) {
    CGuiSlotItem* pItem = pSource->GetSelectedItem();
    if (pItem) {
        pItem->m_Label.SetColor(CColor3f(0.75f, 0.61f, 0.13f));
        int nItemID = pSource->GetSelectedItem()->m_nItemID;
        CObjectID oid = m_oidTarget;
        CGameObject* pObj = g_pApp->GetGame()->GetObjectByID(oid);
        if (pObj) {
            pObj->GetComponent(nItemID)->MarkDirty();
            pObj->GetComponent(nItemID)->RefreshDisplay();
        }
    }
}

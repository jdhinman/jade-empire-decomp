// Function: je_crt_0057f160
// Address:  0x0057f160 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:51:07.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057f160
/*
 * Notes:
 * Subsystem: BioWare Jade Empire HUD / Status Icon Panel Management (Engine_Runtime_CRT.cpp). Function je_crt_0057f160 (VA 0x0057F160, 260 bytes) is `CGuiStatusPanel::AddStatusIcon(int nIconId)`, invoked from `CGuiNotificationQueue::PostNotification` (`je_crt_0057f860`) to lazily instantiate, texture, register, and position a 32x32 HUD status icon widget for the requested status icon ID if one is not already active.
 * 
 * ABI & Register Mapping: `__thiscall` with 1 stack argument (`int nIconId` at `[esp+0x44]`; callee cleans 4 bytes via `ret 0x4`, void return). Establishes an MSVC `/EHsc` SEH unwind frame (`fs:0x0`, `sub esp, 0x30`, EH state 0 -> -1 guarding `new CGuiIconSlot` so `operator delete` frees the 0x208-byte allocation if `CGuiControl::CGuiControl()` throws). `this` enters in ECX and is saved in ESI; `nIconId` is cached in EBX; EDI is shrink-wrapped past the duplicate check to hold the newly allocated `CGuiIconSlot* pSlot`, and is advanced by `+4` (`add edi, 0x4`) to point directly to `&pSlot->m_control` for `AddChildControl` and virtual `SetExtent`.
 * 
 * Struct Layouts & Callees: `CGuiStatusPanel` holds `CGuiRect m_rcExtent` (`{x, y, w, h}`) at `+0x04..+0x13`, `CExoPointerArray m_aIconSlots` (`CExoArrayList<CGuiIconSlot*>`) at `+0x4B4..+0x4BF`, and an array of 12-byte `CExoString m_sIconNames[16]` at `+0x4C0` (indexed via `lea ecx, [ebx+ebx*2]; lea ecx, [esi+ecx*4+0x4C0]`). `CGuiIconSlot` (0x208 bytes) packs `int m_nIconId` at `+0x00` followed by `CGuiControl m_control` at `+0x04` (with embedded `CGuiTexture m_texture` at `+0xEC` relative to `CGuiControl` / `+0xF0` relative to `CGuiIconSlot` and virtual `SetExtent(const CGuiRect&)` at vtable slot 1 / `+0x04`). Callees: `je_crt_0057ec50` (`FindIconSlot`), `je_crt_006b27aa` (`operator new(0x208)`), `je_game_00513d20` (`CGuiControl::CGuiControl`), `je_crt_004064a0` (`CExoArrayList::Add`), `je_crt_00653f10` (`CExoString::CStr`), `je_res_00656c00` (`CResRef::CResRef`), `je_crt_00526b70` (`CGuiTexture::SetResRef`), and `je_ui_0051d460` (`AddChildControl`).
 * 
 * Algorithm & Edge Cases: Calls `FindIconSlot(nIconId)`; if already present (`>= 0`), returns immediately without allocating. Otherwise allocates `new CGuiIconSlot`, initializes `m_nIconId = nIconId`, appends to `m_aIconSlots`, constructs a 16-byte `CResRef` from `m_sIconNames[nIconId].CStr()`, binds the texture via `SetResRef(resRef, 0)`, registers `&pSlot->m_control` as a child control, and places it at `(0, m_rcExtent.m_nHeight - 32, 32, 32)` via virtual `SetExtent`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Representing `CResRef` as `unsigned int[4]` avoids triggering `/GS` buffer cookies (`sub esp, 0x30`), caching `int nExisting = FindIconSlot(nIconId)` preserves `esi=this` / `edi=pSlot`, and inlining `CExoPointerArray::AddSlot(CGuiIconSlot* pSlot, int nId)` with `void* pRaw = pSlot;` before `pSlot->m_nIconId = nId; Add(pRaw);` overlays `pRaw` onto the dead parameter slot `[esp+0x4c]` and orders `mov DWORD PTR [esp+0x50], edi` immediately before `mov DWORD PTR [edi], ebx` at L31-L32 for a 100% 75/75 instruction match.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    const char* CStr() const;
};

struct CResRef {
    unsigned int m_resRef[4];
    CResRef(const char* sName);
};

struct CGuiRect {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiTexture {
    void SetResRef(const CResRef& resRef, int bFlag);
};

struct CGuiControl {
    unsigned char m_pad00[0xEC];
    CGuiTexture m_texture;
    unsigned char m_padF1[0x113];

    CGuiControl();
    virtual void VFunc00();
    virtual void SetExtent(const CGuiRect& rcExtent);
};

struct CGuiIconSlot {
    int m_nIconId;
    CGuiControl m_control;
};

struct CExoPointerArray {
    int m_nNumElements;
    int m_nAllocatedSize;
    void** m_pElements;

    void Add(void* const& pElement);
    void AddSlot(CGuiIconSlot* pSlot, int nId) {
        void* pRaw = pSlot;
        pSlot->m_nIconId = nId;
        Add(pRaw);
    }
};

struct CGuiStatusPanel {
    unsigned char m_pad00[0x4];
    CGuiRect m_rcExtent;
    unsigned char m_pad14[0x4A0];
    CExoPointerArray m_aIconSlots;
    CExoString m_sIconNames[16];

    int FindIconSlot(int nIconId);
    void AddChildControl(CGuiControl* pControl);
    CGuiRect GetExtent() const { return m_rcExtent; }

    void AddStatusIcon(int nIconId);
};

void CGuiStatusPanel::AddStatusIcon(int nIconId) {
    int nExisting = FindIconSlot(nIconId);
    if (nExisting >= 0) {
        return;
    }
    CGuiIconSlot* pSlot = new CGuiIconSlot;
    m_aIconSlots.AddSlot(pSlot, nIconId);

    CResRef resRef(m_sIconNames[nIconId].CStr());
    pSlot->m_control.m_texture.SetResRef(resRef, 0);

    AddChildControl(&pSlot->m_control);

    CGuiRect rcPanel = GetExtent();
    CGuiRect rcIcon;
    rcIcon.m_nWidth = 32;
    rcIcon.m_nHeight = 32;
    rcIcon.m_nX = 0;
    rcIcon.m_nY = rcPanel.m_nHeight - 32;
    pSlot->m_control.SetExtent(rcIcon);
}

// Function: je_crt_0056bac0
// Address:  0x0056bac0 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:43:51.554Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056bac0
/*
 * Notes:
 * Subsystem: BioWare Jade Empire GUI / Journal & Codex Panel Selection Handler (Engine_Runtime_CRT.cpp). Function je_crt_0056bac0 (VA 0x0056BAC0, 255 bytes) handles selection of a list item in the journal/codex panel (`CGuiJournalPanel::OnEntrySelected`), copying the selected entry's header text block to the panel's selected-header widget and setting three action-button alpha values (`0x38C`, `0xE94`, `0x116C`) to `1.0f` when the entry has both a valid title and a non-empty gender-localized description string, or dimming them to `0.3f` otherwise.
 * 
 * ABI & Register Mapping: `__thiscall` with 2 stack arguments (`CGuiListItem* pItem` at `[esp+0x14]`, unused `int32_t nUnused` reused as the `fAlpha` float slot at `[esp+0x20]`; callee cleans 8 bytes via `ret 0x8`, void return). Frame size is `sub esp, 0xc` holding the 12-byte sret `CJadeString sDesc` (`[esp+0x10..0x1b]`). `this` enters in ECX and is saved in EBP; EDI is shrink-wrapped past the null check to hold `pEntry` and later `pPlayer`; EBX and ESI are shrink-wrapped past the second null check to hold `nIndex` (`pEntry->m_nEntryIndex`) and `pEntries` (`&m_aJournalEntries`, later `ppEntry`).
 * 
 * Struct Layouts & Callees: `CGuiListItem` exposes virtual `GetEntryData()` at vtable slot 18 (`+0x48`), returning `CGuiJournalListEntry*` with `int32_t m_nEntryIndex` at `+0x4C` and `CGuiTextBlock m_cHeaderText` at `+0x28C`. `CGuiJournalPanel` stores three button alpha floats at `+0x38C`, `+0xE94`, and `+0x116C`, plus `m_cSelectedHeader` at `+0x15B8`. `CServerExoApp` (`g_pServerExoApp`) exposes `CServerExoAppInternal* m_pInternal` at `+0xA0`, which embeds `CExoArrayList<CJournalEntry*> m_aJournalEntries` at `+0x2E4`. Each `CJournalEntry` has `CExoLocString m_cDescription` at `+0x14` and `m_cTitle` at `+0x28`. `CPlayerCreature` exposes virtual `unsigned char GetGender()` at vtable `+0xC4` (slot 49). Callees: `je_ui_005276a0` (`CopyTo`), `je_res_006531f0` (`CExoDebug::Assert` at `exobase.h:0x72b`), `je_res_00654ed0` (`IsValid`), `je_game_00424700` (`GetPlayer`), `je_crt_00438330` (`CExoArrayList::operator[]`), `je_game_00654840` (`CExoLocString::GetString(unsigned char) const`), and `je_render_005a1a50` (`CExoString::~CExoString`).
 * 
 * Edge Cases & Invariants: Safely returns early if `pItem` or `pItem->GetEntryData()` is NULL. Bounds-checks `nIndex` against `[0, m_nCount)` before testing `m_cTitle.IsValid()`. Destroys the temporary `sDesc` (`~CJadeString() throw()`, omitting `fs:0x0` SEH) before storing `fAlpha` (`0x3E99999A` = `0.3f` or `0x3F800000` = `1.0f`) to all three button alpha fields.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Matching BioWare's authentic signatures `unsigned char CPlayerCreature::GetGender()` and `CJadeString CExoLocString::GetString(unsigned char nGender) const` (passed directly without an `int32_t nGender` temporary) causes VC7.1 to hoist `lea ecx, [esp+0x10]` ahead of `push eax` at L49-L51, while accessing `m_pInternal` via inline `CServerExoApp::GetInternal()` preserves `ebx = nIndex` and `edi = pPlayer` across `GetPlayer()` and `GetElementPtr()`, achieving a 100% 76/76 instruction match (255 bytes, stack_delta=0).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t    m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CJadeString {
    char*    m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ~CJadeString() throw();

    bool IsEmpty() const {
        return (m_sString == 0 || m_sString[0] == '\0');
    }
};

struct CExoLocString {
    int32_t IsValid();
    CJadeString GetString(unsigned char nGender) const;
};

struct CJournalEntry {
    uint8_t       m_pad00[0x14];
    CExoLocString m_cDescription;
    uint8_t       m_pad15[0x13];
    CExoLocString m_cTitle;
};

struct CJournalEntryArray {
    int32_t         m_nCount;
    int32_t         m_nAllocated;
    CJournalEntry** m_pElements;

    CJournalEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    CJournalEntry** GetElementPtr(int32_t nIndex);
};

struct CPlayerObject {
    virtual ~CPlayerObject();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual void UnusedVfn18();
    virtual void UnusedVfn1C();
    virtual void UnusedVfn20();
    virtual void UnusedVfn24();
    virtual void UnusedVfn28();
    virtual void UnusedVfn2C();
    virtual void UnusedVfn30();
    virtual void UnusedVfn34();
    virtual void UnusedVfn38();
    virtual void UnusedVfn3C();
    virtual void UnusedVfn40();
    virtual void UnusedVfn44();
    virtual void UnusedVfn48();
    virtual void UnusedVfn4C();
    virtual void UnusedVfn50();
    virtual void UnusedVfn54();
    virtual void UnusedVfn58();
    virtual void UnusedVfn5C();
    virtual void UnusedVfn60();
    virtual void UnusedVfn64();
    virtual void UnusedVfn68();
    virtual void UnusedVfn6C();
    virtual void UnusedVfn70();
    virtual void UnusedVfn74();
    virtual void UnusedVfn78();
    virtual void UnusedVfn7C();
    virtual void UnusedVfn80();
    virtual void UnusedVfn84();
    virtual void UnusedVfn88();
    virtual void UnusedVfn8C();
    virtual void UnusedVfn90();
    virtual void UnusedVfn94();
    virtual void UnusedVfn98();
    virtual void UnusedVfn9C();
    virtual void UnusedVfnA0();
    virtual void UnusedVfnA4();
    virtual void UnusedVfnA8();
    virtual void UnusedVfnAC();
    virtual void UnusedVfnB0();
    virtual void UnusedVfnB4();
    virtual void UnusedVfnB8();
    virtual void UnusedVfnBC();
    virtual void UnusedVfnC0();
    virtual unsigned char GetGender();
};

struct CServerExoAppInternal {
    uint8_t            m_pad00[0x2e4];
    CJournalEntryArray m_aJournalEntries;

    CPlayerObject* GetPlayer();
};

struct CServerExoApp {
    uint8_t                m_pad00[0xa0];
    CServerExoAppInternal* m_pInternal;
    CServerExoAppInternal* GetInternal() { return m_pInternal; }
};

extern CServerExoApp* g_pServerExoApp;

struct CGuiTextBlock {
    void CopyTo(CGuiTextBlock* pDest);
};

struct CGuiJournalListEntry {
    uint8_t       m_pad00[0x4c];
    int32_t       m_nEntryIndex;
    uint8_t       m_pad50[0x23c];
    CGuiTextBlock m_cHeaderText;
};

struct CGuiListItem {
    virtual ~CGuiListItem();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual void UnusedVfn18();
    virtual void UnusedVfn1C();
    virtual void UnusedVfn20();
    virtual void UnusedVfn24();
    virtual void UnusedVfn28();
    virtual void UnusedVfn2C();
    virtual void UnusedVfn30();
    virtual void UnusedVfn34();
    virtual void UnusedVfn38();
    virtual void UnusedVfn3C();
    virtual void UnusedVfn40();
    virtual void UnusedVfn44();
    virtual CGuiJournalListEntry* GetEntryData();
};

struct CGuiJournalPanel {
    uint8_t       m_pad00[0x38c];
    float         m_fButtonAlpha1;
    uint8_t       m_pad390[0xb04];
    float         m_fButtonAlpha2;
    uint8_t       m_padE98[0x2d4];
    float         m_fButtonAlpha3;
    uint8_t       m_pad1170[0x448];
    CGuiTextBlock m_cSelectedHeader;

    void OnEntrySelected(CGuiListItem* pItem, int32_t nUnused);
};

void CGuiJournalPanel::OnEntrySelected(CGuiListItem* pItem, int32_t nUnused) {
    if (pItem == 0) {
        return;
    }

    CGuiJournalListEntry* pEntry = pItem->GetEntryData();
    if (pEntry == 0) {
        return;
    }

    pEntry->m_cHeaderText.CopyTo(&m_cSelectedHeader);

    float fAlpha = 0.3f;
    CJournalEntryArray* pEntries = &g_pServerExoApp->GetInternal()->m_aJournalEntries;
    int32_t nIndex = pEntry->m_nEntryIndex;

    if ((*pEntries)[nIndex]->m_cTitle.IsValid()) {
        CPlayerObject* pPlayer = g_pServerExoApp->GetInternal()->GetPlayer();
        CJournalEntry** ppEntry = pEntries->GetElementPtr(nIndex);
        CJadeString sDesc = (*ppEntry)->m_cDescription.GetString(pPlayer->GetGender());
        if (!sDesc.IsEmpty()) {
            fAlpha = 1.0f;
        }
    }

    m_fButtonAlpha1 = fAlpha;
    m_fButtonAlpha2 = fAlpha;
    m_fButtonAlpha3 = fAlpha;
}

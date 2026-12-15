// Function: je_crt_00556ec0
// Address:  0x00556ec0 (445 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:47:22.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556ec0
/*
 * Notes:
 * CGuiLoadSaveMenu::UpdateSavePreviewImage refreshes the save-game thumbnail texture in the load/save GUI menu. It uses `__thiscall` (`ret 0x8`), taking `(CGuiListItem* pItem, int nUnused)`.
 * 
 * Key structures and offsets:
 * - `CGuiLoadSaveMenu::m_previewImage` (`+0x160c`): `CGuiTextureControl` exposing `SetTexture(const CResRef&, int)`.
 * - `CGuiLoadSaveMenu::m_fPreviewDelay` (`+0x2ad8`): `float` cooldown timer; preview updates are skipped while `> 0.0f`.
 * - `CGuiItemControl::m_sSaveFolder` (`+0x4cc` on the control returned by `CGuiListItem` vtable `+0x48`): 12-byte `CExoString` naming the save directory.
 * - `CExoBase::m_pAliasList` (`+0xc` on `g_pExoBase`): resolves the `"SAVE:"` path alias via `ResolveAlias(sImagePath, 3, 0)`.
 * - Globals: `g_bSavePreviewDisabled` guards early exit; `g_bForceReloadTexture` is toggled to `1` around unloading and re-binding `"SaveImage"` so the renderer reloads the newly decoded preview texture from disk instead of reusing a cached entry.
 * 
 * Algorithm & edge cases:
 * 1. Returns immediately if `g_bSavePreviewDisabled != 0` or `m_fPreviewDelay > 0.0f`.
 * 2. If `pItem == 0`, sets `m_previewImage` to `"jadelogo"` and returns.
 * 3. Formats `"SAVE:%s\\SaveImage"` using `m_sSaveFolder`, resolves the alias, and calls `LoadSavePreviewTexture(&sImagePath, 1)`.
 * 4. On success (`== 0`), clears the texture (`""`), sets `g_bForceReloadTexture = 1`, unloads `"SaveImage"`, binds `"SaveImage"`, and resets `g_bForceReloadTexture = 0`. On failure, falls back to `"jadelogo"`.
 * 
 * Codegen note: Accessing `m_pAliasList` via inline `CExoBase::GetAliasList()` hoists the `ecx` `this`-pointer load ahead of the `ResolveAlias` argument pushes, matching all 114 instructions and SEH states `0..2`.
 */

struct CResRef {
    unsigned int m_resRef[4];
    CResRef(const char* szName);
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    CExoString(const CExoString& rhs);
    ~CExoString();

    CExoString& operator=(const CExoString& rhs);
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

struct CExoAliasList {
    CExoString ResolveAlias(const CExoString& sPath, int nType, int bFlag);
};

struct CExoBase {
    unsigned char m_pad00[0xc];
    CExoAliasList* m_pAliasList;
    CExoAliasList* GetAliasList() { return m_pAliasList; }
};

extern CExoBase* g_pExoBase;
extern int g_bSavePreviewDisabled;
extern int g_bForceReloadTexture;

extern int LoadSavePreviewTexture(const CExoString* pPath, int bFlag);
extern void UnloadTextureByName(const char* szName);

struct CGuiItemControl {
    unsigned char m_pad00[0x4cc];
    CExoString m_sSaveFolder;
};

class CGuiListItem {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual CGuiItemControl* GetItemControl() = 0;
};

struct CGuiTextureControl {
    void SetTexture(const CResRef& resRef, int bFlag);
};

class CGuiLoadSaveMenu {
public:
    unsigned char m_pad00[0x160c];
    CGuiTextureControl m_previewImage;
    unsigned char m_pad160d[0x14cb];
    float m_fPreviewDelay;

    void UpdateSavePreviewImage(CGuiListItem* pItem, int nUnused);
};

void CGuiLoadSaveMenu::UpdateSavePreviewImage(CGuiListItem* pItem, int nUnused) {
    if (g_bSavePreviewDisabled != 0 || m_fPreviewDelay > 0.0f) {
        return;
    }

    if (pItem == 0) {
        m_previewImage.SetTexture("jadelogo", 0);
        return;
    }

    CExoString sSaveFolder(pItem->GetItemControl()->m_sSaveFolder);
    CExoString sImagePath;
    sImagePath.Format("SAVE:%s\\SaveImage", sSaveFolder.CStr());
    sImagePath = g_pExoBase->GetAliasList()->ResolveAlias(sImagePath, 3, 0);

    if (LoadSavePreviewTexture(&sImagePath, 1) == 0) {
        m_previewImage.SetTexture("", 0);
        g_bForceReloadTexture = 1;
        UnloadTextureByName("SaveImage");
        m_previewImage.SetTexture("SaveImage", 0);
        g_bForceReloadTexture = 0;
    } else {
        m_previewImage.SetTexture("jadelogo", 0);
    }
}

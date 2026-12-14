// Function: je_ui_005271c0
// Address:  0x005271c0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:56:22.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005271c0
/*
 * Notes:
 * CGuiBorder::SetFillTexture updates the fill texture resource reference on a GUI border/panel widget and reloads its backing render quad texture when changed or forced.
 * 
 * Subsystem & Parameters:
 * - Part of the Aurora GUI subsystem (CGuiBorder, __thiscall, cleans 8 bytes via ret 0x8).
 * - Takes const CResRef& resTexture and int bForceReload.
 * 
 * Key Struct Layout & Offsets:
 * - CGuiBorder::m_resFillTexture (16-byte CResRef) starts at +0x00; CGuiQuad* m_pQuad resides at +0x28.
 * - CGuiQuad stores its bounds block at +0x04 and CAurTexture* m_pTexture at +0x68, with vtable slot +0x04 corresponding to ApplyTextureBounds(void*).
 * 
 * Algorithm & Side Effects:
 * - Checks if resTexture != m_resFillTexture or bForceReload is non-zero; otherwise returns immediately.
 * - Assigns m_resFillTexture = resTexture (CResRef::operator= returning CResRef by value).
 * - If m_pQuad is non-null, deletes any existing m_pQuad->m_pTexture via virtual deleting destructor (vtable[0](1)) and clears the pointer to null.
 * - If m_resFillTexture.IsValid() succeeds, extracts the null-terminated name into a 17-byte stack buffer via GetResRefStr, loads the texture with LoadAurTexture, refreshes the texture cache, and if the new texture is non-null calls m_pQuad->ApplyTextureBounds(&m_pQuad->m_sBounds).
 * 
 * Compiler Codegen Notes:
 * - Declaring char szName[17] triggers MSVC 7.1's /GS stack security cookie with a 0x18-byte frame and overlaps the 16-byte hidden return temporary of CResRef::operator= at [esp+0x8], matching all 59 instructions identically.
 */

struct CResRef {
    char m_resRef[16];

    int operator!=(const CResRef& rhs) const;
    CResRef operator=(const CResRef& rhs);
    int IsValid() const;
    void GetResRefStr(char* pOut) const;
};

class CAurTexture {
public:
    virtual ~CAurTexture();
};

extern "C" CAurTexture* LoadAurTexture(const char* szName);
extern "C" void RefreshTextureCache();

class CGuiQuad {
public:
    virtual ~CGuiQuad();
    virtual void ApplyTextureBounds(void* pBounds);

    unsigned char m_sBounds[0x64];
    CAurTexture* m_pTexture;
};

class CGuiBorder {
public:
    CResRef m_resFillTexture;
    unsigned char m_pad10[0x18];
    CGuiQuad* m_pQuad;

    void SetFillTexture(const CResRef& resTexture, int bForceReload);
};

void CGuiBorder::SetFillTexture(const CResRef& resTexture, int bForceReload)
{
    if (resTexture != m_resFillTexture || bForceReload)
    {
        m_resFillTexture = resTexture;
        if (m_pQuad != 0)
        {
            if (m_pQuad->m_pTexture != 0)
            {
                delete m_pQuad->m_pTexture;
                m_pQuad->m_pTexture = 0;
            }
            if (m_resFillTexture.IsValid())
            {
                char szName[17];
                m_resFillTexture.GetResRefStr(szName);
                m_pQuad->m_pTexture = LoadAurTexture(szName);
                RefreshTextureCache();
                if (m_pQuad->m_pTexture != 0)
                {
                    m_pQuad->ApplyTextureBounds(&m_pQuad->m_sBounds);
                }
            }
        }
    }
}

// Function: je_render_0064b080
// Address:  0x0064b080 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:29:19.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b080
/*
 * Notes:
 * CTexSlot::SetTexture (0x0064b080, 242 bytes) binds a named texture to a renderer material/emitter slot embedded at offset +0x29c inside a parent renderer object. If m_pTex (+0x08) is already bound, it decrements m_pTex->m_nRefCount (+0x18) and clears m_pTex. It then scans g_ppTextures[0..g_nNumTextures-1] using case-insensitive 16-character comparison (_strnicmp at 0x006b2c80) against each entry name at +0x08; if not found, it allocates a new 0x24-byte CTexture(szName) (0x005d9ef0) under EH state 0. After incrementing m_pTex->m_nRefCount, it notifies the enclosing parent at (char*)this - 0x29c via OnTextureChanged() (0x0064a5f0), updates m_fField6C (+0x6c) to m_pTex->m_pInfo20->m_fVal04 * scale (or 16.0f if m_pInfo20 is null), and returns the matched index. Modders replacing textures must keep names within 16 characters and case-insensitively unique.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

extern "C" int32_t CompareTexName(const char* a, const char* b, uint32_t n);

struct CTexInfo {
    int32_t m_nPad00;
    float m_fVal04;
};

struct CTexture {
    int32_t m_nPad00;
    int32_t m_nPad04;
    char m_szName[16];
    int32_t m_nRefCount;
    int32_t m_nPad1C;
    CTexInfo* m_pInfo20;

    CTexture(const char* szName);
};

extern int32_t g_nNumTextures;
extern CTexture** g_ppTextures;
extern float g_fTexScale;

struct CParent {
    void OnTextureChanged();
};

struct CTexSlot {
    int32_t m_nPad00;
    int32_t m_nPad04;
    CTexture* m_pTex;
    char m_pad0C[0x6c - 0x0c];
    float m_fField6C;

    int32_t SetTexture(const char* szName);
};

int32_t CTexSlot::SetTexture(const char* szName) {
    if (m_pTex != 0) {
        m_pTex->m_nRefCount--;
        m_pTex = 0;
    }
    int32_t i;
    for (i = 0; i < g_nNumTextures; ++i) {
        if (CompareTexName(g_ppTextures[i]->m_szName, szName, 16) == 0) {
            m_pTex = g_ppTextures[i];
            break;
        }
    }
    if (m_pTex == 0) {
        m_pTex = new CTexture(szName);
    }
    m_pTex->m_nRefCount++;
    ((CParent*)((char*)this - 0x29c))->OnTextureChanged();
    if (m_pTex->m_pInfo20 != 0) {
        m_fField6C = m_pTex->m_pInfo20->m_fVal04 * 0.5f;
    } else {
        m_fField6C = 16.0f;
    }
    return i;
}

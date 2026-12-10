// Function: je_crt_00526d20
// Address:  0x00526d20 (412 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:50:40.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526d20
/*
 * Notes:
 * Subsystem: GUI Border & Nine-Slice Layout Engine (Engine_Runtime_CRT.cpp).
 * Role: Computes and returns by value (`CGuiRect`, hidden sret pointer) the interior client bounding rectangle of a nine-slice GUI border element after accounting for corner/edge textures, tiling threshold, and inner margin expansion.
 * 
 * Parameters & Key Struct Offsets (`CGuiBorderElement*` in `ecx`):
 * - `+0x04..+0x10`: `m_nLeft`, `m_nTop`, `m_nWidth`, `m_nHeight` (outer control rectangle).
 * - `+0x58`: `m_nOverrideCornerSize` (explicit square corner/tile override; takes precedence over textures).
 * - `+0x5c`: `m_nMargin` (margin adjustment subtracted from `m_nLeft`/`m_nTop` and added `2 * m_nMargin` to `m_nWidth`/`m_nHeight`).
 * - `+0xa8`: `m_pParent` (optional parent border element whose `m_pCornerTexture->GetWidth()` supplies a fallback uniform corner/tile size when both parent corner and edge textures exist).
 * - `+0xb4`, `+0xb8`: `m_pCornerTexture` and `m_pEdgeTexture` (`CGuiTexture*` with virtual `GetWidth()` at `+0x08` and `GetHeight()` at `+0x0c`).
 * 
 * Algorithm & Compiler Codegen Details:
 * First resolves `(nCornerW, nCornerH, nTileSize)` via the inline `GetCornerOverrideSize()` helper (if non-zero, sets all three to the override size; otherwise queries own corner/edge texture dimensions when both textures and control dimensions are non-zero; else zeroes all three). For each axis independently, computes available interior span `avail = size - 2 * corner` and whole tile count `tiles = tileSize ? avail / tileSize : 0`. If `avail > 0 && (tiles != 0 || tileSize / 2 <= avail)`, places the interior edge at `origin + corner` and sets extent to `MaxInt(0, avail)` (which MSVC 7.1 lowers to a branchless `setl/sub/and` clamp); otherwise collapses extent to `0` centered at `origin + size / 2`. Finally applies `m_nMargin` expansion and copies the local `CGuiRect` into the hidden return slot. Ordering the zero assignments in the fallback `else` as `nTileSize, nCornerH, nCornerW` causes MSVC 7.1 to coalesce the shared zero register into `ebp`. Modders reskinning HUD frames can adjust corner/edge texture dimensions or `+0x5c` margin to control inner content insets.
 */

inline int MaxInt(int a, int b) {
    return (a > b) ? a : b;
}

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTexture {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int GetWidth();   // +0x8
    virtual int GetHeight();  // +0xc
};

class CGuiBorderElement {
public:
    unsigned char m_pad00[0x4];
    int m_nLeft;                      // +0x4
    int m_nTop;                       // +0x8
    int m_nWidth;                     // +0xc
    int m_nHeight;                    // +0x10
    unsigned char m_pad14[0x44];
    int m_nOverrideCornerSize;        // +0x58
    int m_nMargin;                    // +0x5c
    unsigned char m_pad60[0x48];
    CGuiBorderElement* m_pParent;     // +0xa8
    unsigned char m_padac[0x8];
    CGuiTexture* m_pCornerTexture;    // +0xb4
    CGuiTexture* m_pEdgeTexture;      // +0xb8

    int GetCornerOverrideSize() {
        int nSize = 0;
        if (m_nOverrideCornerSize != 0) {
            nSize = m_nOverrideCornerSize;
        } else if (m_pParent != 0 && m_pParent->m_pCornerTexture != 0 && m_pParent->m_pEdgeTexture != 0) {
            nSize = m_pParent->m_pCornerTexture->GetWidth();
        }
        return nSize;
    }

    CGuiRect GetInnerRect();
};

CGuiRect CGuiBorderElement::GetInnerRect() {
    int nCornerW;
    int nCornerH;
    int nTileSize;

    if (GetCornerOverrideSize() != 0) {
        int nSize = GetCornerOverrideSize();
        nTileSize = nSize;
        nCornerW = nSize;
        nCornerH = nSize;
    } else if (m_pCornerTexture != 0 && m_pEdgeTexture != 0 && m_nHeight != 0 && m_nWidth != 0) {
        nCornerH = m_pCornerTexture->GetWidth();
        nCornerW = m_pCornerTexture->GetHeight();
        m_pEdgeTexture->GetWidth();
        nTileSize = m_pEdgeTexture->GetHeight();
    } else {
        nTileSize = 0;
        nCornerH = 0;
        nCornerW = 0;
    }

    CGuiRect rc;
    int nAvailW = m_nWidth - nCornerW * 2;
    int nTilesX = (nTileSize != 0) ? (nAvailW / nTileSize) : 0;
    if (nAvailW > 0 && (nTilesX != 0 || nTileSize / 2 <= nAvailW)) {
        rc.m_nLeft = m_nLeft + nCornerW;
        rc.m_nWidth = MaxInt(0, nAvailW);
    } else {
        rc.m_nLeft = m_nLeft + m_nWidth / 2;
        rc.m_nWidth = 0;
    }

    int nAvailH = m_nHeight - nCornerH * 2;
    int nTilesY = (nTileSize != 0) ? (nAvailH / nTileSize) : 0;
    if (nAvailH > 0 && (nTilesY != 0 || nTileSize / 2 <= nAvailH)) {
        rc.m_nTop = m_nTop + nCornerH;
        rc.m_nHeight = MaxInt(0, nAvailH);
    } else {
        rc.m_nTop = m_nTop + m_nHeight / 2;
        rc.m_nHeight = 0;
    }

    rc.m_nTop -= m_nMargin;
    rc.m_nLeft -= m_nMargin;
    rc.m_nWidth += m_nMargin * 2;
    rc.m_nHeight += m_nMargin * 2;

    return rc;
}

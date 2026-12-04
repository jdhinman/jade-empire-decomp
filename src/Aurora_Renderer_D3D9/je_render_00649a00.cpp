// Function: je_render_00649a00
// Address:  0x00649a00 (549 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:15:05.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00649a00
/*
 * Notes:
 * Purpose: Transforms a 3D world/UI pick point into an Aurora text-box's local coordinate space and maps it to the corresponding visible text line and character cursor column in Aurora_Renderer_D3D9.cpp.
 * Inputs & ABI: __thiscall taking a 12-byte Vector3 vPoint by value (ret 0xc), returning int32_t (1 if the point hits an existing line within m_nNumLines, 0 otherwise). Adjusts this by -0x228 to access the enclosing AurSpatialBase position (+0x04) and orientation quaternion (+0x10).
 * Behavior: Computes diff = vPoint - base->m_vPosition, conjugates base->m_qOrientation via QuatConjugate (sub_005c1070), and rotates diff into localPos (fast-pathing identity quaternions when q->w == 1.0f or -1.0f). Subtracts m_fTopOffset from localPos.y, initializes curY = (m_fBoxHeight - m_fTotalTextHeight) * m_fVertAlign, and walks visible lines from m_nFirstVisibleLine while -localPos.y >= curY. If the resulting lineIdx is within [m_nFirstVisibleLine, m_nNumLines), computes the horizontally aligned xOffset, sets m_nCursorLine = lineIdx and m_nField14 = -1, calls m_pFont->HitTestTextLine (sub_005d9dd0) at localPos.x - xOffset, and returns 1. Otherwise clamps to the end of the last line (passing x = 1000000.0f) or resets cursor state to 0/-1 and returns 0.
 * Modding Relevance: Useful for UI/HUD scaling, widescreen cursor hit-testing fixes, and custom editable text boxes in Jade Empire, since vertical/horizontal alignment offsets and the -0x228 spatial subobject offset directly govern text cursor placement.
 */

#include "je_common.h"

struct AurQuat {
    float w, x, y, z;
};

extern AurQuat *__cdecl QuatConjugate(AurQuat *out, const AurQuat *in);

struct AurFont {
    void HitTestTextLine(int32_t *outCol, const char *text, float x, int32_t flags);
};

struct TextLine {
    uint32_t m_nField00;
    const char *m_pText;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    float m_fWidth;
    float m_fHeight;
};

struct AurSpatialBase {
    uint32_t m_nPad00;
    Vector3 m_vPosition;
    AurQuat m_qOrientation;
    uint8_t m_pad20[0x208];
};

struct AurTextBox {
    uint32_t m_nField00;
    uint32_t m_nField04;
    AurFont *m_pFont;
    int32_t m_nCursorCol;
    int32_t m_nCursorLine;
    int32_t m_nField14;
    int32_t m_nField18;
    float m_fHorizAlign;
    float m_fVertAlign;
    TextLine **m_pLines;
    int32_t m_nNumLines;
    uint8_t m_pad2C[0x18];
    int32_t m_nFirstVisibleLine;
    int32_t m_nVisibleLines;
    uint32_t m_nField4C;
    float m_fBoxWidth;
    float m_fBoxHeight;
    uint32_t m_nField58;
    float m_fTotalTextHeight;
    float m_fTopOffset;

    int32_t HitTestPoint(Vector3 vPoint);
};

int32_t AurTextBox::HitTestPoint(Vector3 vPoint) {
    AurSpatialBase *base = (AurSpatialBase *)((char *)this - 0x228);
    Vector3 diff;
    diff.x = vPoint.x - base->m_vPosition.x;
    diff.y = vPoint.y - base->m_vPosition.y;
    diff.z = vPoint.z - base->m_vPosition.z;

    AurQuat qInvBuf;
    const AurQuat *q = QuatConjugate(&qInvBuf, &base->m_qOrientation);
    Vector3 localPos;
    if (q->w == 1.0f || q->w == -1.0f) {
        localPos = diff;
    } else {
        float xx = q->x * q->x;
        float yy = q->y * q->y;
        float zz = q->z * q->z;
        float fx1 = q->x;
        float xy = fx1 * q->y;
        float fx2 = q->x;
        float xz = fx2 * q->z;
        float yz = q->y * q->z;
        float wx = q->w * q->x;
        float wy = q->w * q->y;
        float wz = q->w * q->z;
        localPos.x = ((xy - wz) * diff.y - (yy + zz) * diff.x + (wy + xz) * diff.z) * 2.0f + diff.x;
        localPos.y = ((yz - wx) * diff.z - (xx + zz) * diff.y + (wz + xy) * diff.x) * 2.0f + diff.y;
        localPos.z = ((xz - wy) * diff.x + (yz + wx) * diff.y - (xx + yy) * diff.z) * 2.0f + diff.z;
    }
    localPos.y -= m_fTopOffset;

    int32_t lineIdx = m_nFirstVisibleLine - 1;
    float curY = (m_fBoxHeight - m_fTotalTextHeight) * m_fVertAlign;

    while (-localPos.y >= curY && lineIdx + 1 < m_nFirstVisibleLine + m_nVisibleLines && lineIdx + 1 < m_nNumLines) {
        curY += m_pLines[lineIdx + 1]->m_fHeight;
        lineIdx++;
    }
    if (-localPos.y >= curY) {
        lineIdx++;
    }
    if (lineIdx < m_nFirstVisibleLine) {
        lineIdx = m_nFirstVisibleLine;
    }
    if (lineIdx >= m_nFirstVisibleLine) {
        if (lineIdx < m_nNumLines) {
            float xOffset = (m_fBoxWidth - m_pLines[lineIdx]->m_fWidth) * m_fHorizAlign;
            m_nCursorLine = lineIdx;
            m_nField14 = -1;
            m_pFont->HitTestTextLine(&m_nCursorCol, m_pLines[lineIdx]->m_pText, localPos.x - xOffset, 0);
            return 1;
        }
        int32_t lastLine = m_nNumLines - 1;
        if (lastLine >= 0) {
            m_nCursorLine = lastLine;
            m_nField14 = -1;
            m_pFont->HitTestTextLine(&m_nCursorCol, m_pLines[lastLine]->m_pText, 1000000.0f, 0);
            return 0;
        }
        m_nCursorLine = 0;
        m_nField14 = 0;
        m_nField18 = 0;
        return 0;
    } else {
        m_nCursorLine = -1;
        m_nField18 = 0;
        return 0;
    }
}

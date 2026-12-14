// Function: je_render_005dfb70
// Address:  0x005dfb70 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:03:18.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dfb70
/*
 * Notes:
 * COrientableNode::GetForwardAxis (VA 0x005dfb70, Aurora_Renderer_D3D9.cpp) is a __thiscall (1 hidden sret arg, ret 0x4) orientation helper that extracts the local +Y forward axis vector from a node's unit quaternion orientation by calling CQuaternion::GetYAxis().
 * 
 * Struct Layout:
 * - COrientableNode+0x88: CQuaternion m_qOrientation (float w at +0x88, x at +0x8c, y at +0x90, z at +0x94).
 * 
 * Return Value:
 * - Returns CVector by value via hidden sret pointer (esp+0x4, returned in eax):
 *   - x = 2.0f * (y * x - w * z)
 *   - y = 1.0f - 2.0f * (x * x + z * z)
 *   - z = 2.0f * (w * x + y * z)
 * 
 * Algorithm & Side Effects:
 * Pure read-only computation with no branches or side effects. Evaluates the second column of the 3x3 rotation matrix corresponding to m_qOrientation (equivalent to rotating (0, 1, 0) by m_qOrientation).
 * 
 * Codegen Notes:
 * Placing the basis-column formula inside an inline CQuaternion::GetYAxis() member method reproduces MSVC 7.1's exact SymCmp commutative fmul operand ordering across all three terms (w*x, y*x, w*z) and matches 28/28 instructions (stack_delta=0) cleanly.
 */

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};
struct CQuaternion {
    float w, x, y, z;
    inline CVector GetYAxis() const {
        return CVector(
            2.0f * (y * x - w * z),
            1.0f - 2.0f * (x * x + z * z),
            2.0f * (w * x + y * z)
        );
    }
};
class COrientableNode {
public:
    unsigned char m_pad00[0x88];
    CQuaternion m_qOrientation;
    CVector GetForwardAxis() const;
};
CVector COrientableNode::GetForwardAxis() const {
    return m_qOrientation.GetYAxis();
}

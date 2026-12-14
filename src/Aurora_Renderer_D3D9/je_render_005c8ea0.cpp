// Function: je_render_005c8ea0
// Address:  0x005c8ea0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:30:37.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8ea0
/*
 * Notes:
 * Sets the Aurora renderer's view transform matrix from a camera position and orientation quaternion by inverting the rotation and negating the translation.
 * 
 * Parameters & Struct Layout:
 * - pPos (const Vector3*): camera world position.
 * - pRot (const Quaternion*): camera world orientation quaternion.
 * - g_nMatrixMode (global int): set to 1 (view/modelview matrix mode) before loading identity.
 * - Local stack frame (0x5c bytes): Vector3 vZero (0x00..0x0b), Quaternion qConj (0x0c..0x1b), Matrix4 mRot (0x1c..0x5b).
 * 
 * Algorithm & Side Effects:
 * - Sets g_nMatrixMode = 1 and calls LoadIdentityMatrix() to reset the active matrix stack top.
 * - Zero-initializes vZero and computes qConj = QuaternionConjugate(&qConj, pRot) to invert the camera rotation.
 * - Builds a pure rotation matrix via MatrixFromPosQuat(&mRot, &vZero, &qConj) and multiplies it into the current matrix stack via MultiplyMatrix(&mRot).
 * - Applies the inverse camera translation via TranslateMatrix(-pPos->x, -pPos->y, -pPos->z).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 allocates all three stack structs consecutively in 0x5c bytes, defers cdecl stack cleanup across the three pointer calls, then reuses 12 bytes of pending argument space (add esp, 0xc) to store the three negated float arguments via fld/fchs/fstp before calling TranslateMatrix and cleaning up 0x68 bytes on return.
 */

#include "je_common.h"

extern int g_nMatrixMode;

extern void LoadIdentityMatrix();
extern Quaternion* QuaternionConjugate(Quaternion* pOut, const Quaternion* pIn);
extern Matrix4* MatrixFromPosQuat(Matrix4* pOut, const Vector3* pPos, const Quaternion* pQuat);
extern void MultiplyMatrix(const Matrix4* pMatrix);
extern void TranslateMatrix(float fX, float fY, float fZ);

void SetCameraViewTransform(const Vector3* pPos, const Quaternion* pRot) {
    Vector3 vZero;
    Quaternion qConj;
    Matrix4 mRot;

    g_nMatrixMode = 1;
    LoadIdentityMatrix();
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    MatrixFromPosQuat(&mRot, &vZero, QuaternionConjugate(&qConj, pRot));
    MultiplyMatrix(&mRot);
    TranslateMatrix(-pPos->x, -pPos->y, -pPos->z);
}

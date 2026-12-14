// Function: je_render_00629dc0
// Address:  0x00629dc0 (3483 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:47:38.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00629dc0
/*
 * Notes:
 * Subsystem: Aurora Renderer / Scene-Graph Hierarchy Transform Traversal (Aurora_Renderer_D3D9.cpp).
 * 
 * Role: CollectWorldTransforms performs a depth-first recursive traversal of an Aurora scene-graph node hierarchy (CAuroraNode), accumulating each node's world-space position (Vector3) and world-space orientation (Quaternion) into two parallel CExoArrayList output arrays in pre-order traversal sequence.
 * 
 * Parameters & Struct Layout:
 * - pNode (CAuroraNode*): Current scene node. Local position m_vPos (Vector3) is at +0x08, local orientation m_qRot (Quaternion, w/x/y/z) is at +0x14, child pointer array m_apChildren (CAuroraNode**) is at +0x2c, and child count m_nNumChildren (int) is at +0x30.
 * - aPositions (CExoArrayList<Vector3>&): Parallel output array of world positions (m_pElements at +0x00, m_nNum at +0x04, m_nAlloc at +0x08).
 * - aOrientations (CExoArrayList<Quaternion>&): Parallel output array of world orientations.
 * - vParentPos (const Vector3&): Accumulated world position of the parent node.
 * - qParentRot (const Quaternion&): Accumulated world orientation of the parent node.
 * 
 * Algorithm & Side Effects:
 * 1. Captures nIdx = aPositions.m_nNum before appending so the child loop can re-index safely into aPositions.m_pElements[nIdx] and aOrientations.m_pElements[nIdx] even if deeper recursive calls reallocate either CExoArrayList buffer (doubling capacity from 8 via Allocate).
 * 2. Computes the node's world position as vParentPos + RotateVector(qParentRot, pNode->m_vPos) (with an identity-quaternion fast path when qParentRot.w == 1.0f || qParentRot.w == -1.0f) and appends it to aPositions.
 * 3. Computes the node's world orientation as qParentRot * pNode->m_qRot via Hamilton quaternion multiplication and appends it to aOrientations.
 * 4. Iterates i from 0 to pNode->m_nNumChildren - 1, recursively calling CollectWorldTransforms on each child using the freshly stored world position and orientation at nIdx.
 * 
 * Compiler Codegen Notes:
 * Compiled with #pragma inline_recursion(on) at default inline depth (8). MSVC 7.1 self-inlines CollectWorldTransforms five levels deep (creating six nested copies with a 0x128-byte stack frame), inlining CExoArrayList::Add and Vector3 operator+ at depth 0 while emitting out-of-line calls to Vector3::operator+, CExoArrayList<Vector3>::Add, and CExoArrayList<Quaternion>::Add at depths 1-5, and a direct recursive call at depth 6. Free-function __forceinline Quaternion operator* and RotateVector match all 1,094 instructions with zero stack delta.
 */

#pragma inline_recursion(on)

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct Quaternion {
    float w, x, y, z;
    Quaternion() {}
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

__forceinline Quaternion operator*(const Quaternion& a, const Quaternion& b) {
    return Quaternion(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    );
}

__forceinline Vector3 RotateVector(const Quaternion& q, const Vector3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.w * q.x;
    float yz = q.z * q.y;
    float wy = q.w * q.y;
    float wz = q.w * q.z;
    return Vector3(
        ((xy - wz) * v.y + (wy + xz) * v.z - (yy + zz) * v.x) * 2.0f + v.x,
        ((yz - wx) * v.z - (xx + zz) * v.y + (wz + xy) * v.x) * 2.0f + v.y,
        ((yz + wx) * v.y - (xx + yy) * v.z + (xz - wy) * v.x) * 2.0f + v.z
    );
}

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nAlloc;

    void Allocate(int nSize);

    inline void Add(const T& elem) {
        if (m_nNum == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }
};

struct CAuroraNode {
    unsigned char m_pad00[0x8];
    Vector3 m_vPos;
    Quaternion m_qRot;
    unsigned char m_pad24[0x8];
    CAuroraNode** m_apChildren;
    int m_nNumChildren;
};

void CollectWorldTransforms(
    CAuroraNode* pNode,
    CExoArrayList<Vector3>& aPositions,
    CExoArrayList<Quaternion>& aOrientations,
    const Vector3& vParentPos,
    const Quaternion& qParentRot)
{
    int nIdx = aPositions.m_nNum;
    aPositions.Add(vParentPos + RotateVector(qParentRot, pNode->m_vPos));
    aOrientations.Add(qParentRot * pNode->m_qRot);
    for (int i = 0; i < pNode->m_nNumChildren; i++) {
        CollectWorldTransforms(
            pNode->m_apChildren[i],
            aPositions,
            aOrientations,
            aPositions.m_pElements[nIdx],
            aOrientations.m_pElements[nIdx]);
    }
}

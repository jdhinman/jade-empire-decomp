// Function: je_render_00608810
// Address:  0x00608810 (488 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:38:40.054Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608810
/*
 * Notes:
 * CAuroraControllerKey::EvaluateQuaternion samples an animated orientation controller track in the Aurora D3D9 renderer, writing the interpolated quaternion to *pOut and returning 1 on success or 0 on unsupported track metadata.
 * 
 * Parameters & Struct Layout:
 * - this (CAuroraControllerKey*): m_nNumRows (uint16 +0x06), m_nTimeKeyStart (uint16 +0x08), m_nDataStart (uint16 +0x0A), m_nColumns (uint8 +0x0C; low nibble = column count, bits 0x30 = interpolation mode: 0x00 linear SLERP, 0x10 Bezier SQUAD).
 * - fTime: sample time; pData (CAuroraControllerData*): time keys (+0x4C) and float data (+0x54); pOut (CAuroraQuaternion*): output in (w, x, y, z) order (w at +0x00).
 * 
 * Algorithm & Edge Cases:
 * - Rejects tracks with column count outside {3, 4, 5} or interpolation bits outside {0x00, 0x10}, returning 0.
 * - Uses FindKeyframe to compute row index nKeyIndex and blend factor fRatio. Boundary rows (0 or m_nNumRows) fetch directly via GetQuaternionKey.
 * - Linear interior frames blend keys nKeyIndex-1 and nKeyIndex via SlerpQuaternion; Bezier frames fetch 4 control quaternions into CExoArrayList<CAuroraQuaternion> via GetBezierQuaternionKeys and evaluate SquadQuaternion(aKeys[0], aKeys[3], aKeys[1], aKeys[2], fRatio).
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) uses one SEH state for aKeys and a 0x44-byte frame; same-TU Allocate/FindKeyframe/GetBezierQuaternionKeys enable escape analysis that keeps nKeyIndex in ebp, aKeys.m_pElement in esi across SquadQuaternion, and overlays aKeys with qEnd at -0x4C.
 */

#include <stddef.h>

struct CAuroraQuaternion {
    float w;
    float x;
    float y;
    float z;

    CAuroraQuaternion() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElement;
    int m_nNum;
    int m_nAlloc;

    CExoArrayList(int nInitialSize = 0) {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pElement = 0;
        Allocate(nInitialSize);
    }

    ~CExoArrayList() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        if (nSize > 0) {
            m_pElement = new T[nSize];
            m_nAlloc = nSize;
        }
    }

    T& operator[](int nIndex) {
        return m_pElement[nIndex];
    }
};

struct CAuroraControllerData {
    unsigned char m_pad00[0x4C];
    unsigned short* m_pTimeKeys;
    unsigned char m_pad50[0x04];
    float* m_pDataValues;
};

CAuroraQuaternion SlerpQuaternion(
    const CAuroraQuaternion& qStart,
    const CAuroraQuaternion& qEnd,
    float fRatio);

CAuroraQuaternion SquadQuaternion(
    const CAuroraQuaternion& qStart,
    const CAuroraQuaternion& qEnd,
    const CAuroraQuaternion& qTangentStart,
    const CAuroraQuaternion& qTangentEnd,
    float fRatio);

class CAuroraControllerKey {
public:
    unsigned char m_pad00[6];
    unsigned short m_nNumRows;
    unsigned short m_nTimeKeyStart;
    unsigned short m_nDataStart;
    unsigned char m_nColumns;
    unsigned char m_pad0D[3];

    __declspec(noinline) void FindKeyframe(
        float fTime,
        CAuroraControllerData* pData,
        int* pKeyIndex,
        float* pRatio)
    {
        *pKeyIndex = pData->m_pTimeKeys[m_nTimeKeyStart];
        *pRatio = fTime;
    }

    void GetQuaternionKey(
        int nKeyIndex,
        CAuroraControllerData* pData,
        CAuroraQuaternion* pOut);

    __declspec(noinline) void GetBezierQuaternionKeys(
        int nKeyIndex,
        CAuroraControllerData* pData,
        CExoArrayList<CAuroraQuaternion>* pOutKeys)
    {
        pOutKeys->Allocate(4);
    }

    int EvaluateQuaternion(
        float fTime,
        CAuroraControllerData* pData,
        CAuroraQuaternion* pOut);
};

int CAuroraControllerKey::EvaluateQuaternion(
    float fTime,
    CAuroraControllerData* pData,
    CAuroraQuaternion* pOut)
{
    int nColumns = m_nColumns & 0x0F;
    bool bBezier = ((m_nColumns & 0x30) == 0x10);

    if ((nColumns != 3 && nColumns != 4 && nColumns != 5) ||
        ((m_nColumns & 0x30) != 0 && (m_nColumns & 0x30) != 0x10)) {
        return 0;
    }

    float fRatio;
    int nKeyIndex;
    FindKeyframe(fTime, pData, &nKeyIndex, &fRatio);

    if (nKeyIndex == 0) {
        GetQuaternionKey(0, pData, pOut);
    } else if (nKeyIndex == m_nNumRows) {
        GetQuaternionKey(m_nNumRows, pData, pOut);
    } else if (!bBezier) {
        CAuroraQuaternion qStart;
        CAuroraQuaternion qEnd;
        GetQuaternionKey(nKeyIndex - 1, pData, &qStart);
        GetQuaternionKey(nKeyIndex, pData, &qEnd);
        *pOut = SlerpQuaternion(qStart, qEnd, fRatio);
    } else {
        CExoArrayList<CAuroraQuaternion> aKeys;
        GetBezierQuaternionKeys(nKeyIndex, pData, &aKeys);
        *pOut = SquadQuaternion(aKeys[0], aKeys[3], aKeys[1], aKeys[2], fRatio);
    }

    return 1;
}

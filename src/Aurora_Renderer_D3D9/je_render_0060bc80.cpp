// Function: je_render_0060bc80
// Address:  0x0060bc80 (455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:00:25.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060bc80
/*
 * Notes:
 * Evaluates a position or orientation animation controller on an Aurora MDL animation node, pairs it with any sibling orientation (type 0x14) or position (type 0x8) controller on the same node, and dispatches the combined transform command to the node's render target.
 * 
 * Parameters & Struct Layout:
 * - this (CAnimController* in ECX): uint32_t m_nType (+0x0), uint16_t m_wDataStart (+0x8), uint8_t m_nFlags (+0xc, low nibble = mode).
 * - pNode (CNodeInstance*): QuatWXYZ m_qDefaultOrientation (+0x14), IRenderTarget* m_pTarget (+0x38, ApplyTransformCommand at vtable +0x230).
 * - pAnimNode (CAnimNode*): CAnimController* m_pControllers (+0x40), int m_nControllerCount (+0x44), float* m_pKeyData (+0x54).
 * - nDataOffset (int): keyframe index offset added to m_wDataStart; fWeight (float): blend weight.
 * - SControllerTransformCmd (packed 13 bytes): float m_fWeight (+0x0), Vec3* m_pPosition (+0x4), QuatWXYZ* m_pOrientation (+0x8), bool m_bPositionDriven (+0xc).
 * 
 * Algorithm & Side Effects:
 * - Reads fTime = pAnimNode->m_pKeyData[m_wDataStart + nDataOffset] and dispatches on (m_nFlags & 0xf):
 *   - Mode 1 or >5: returns immediately.
 *   - Mode 2 (position-driven): evaluates position via EvaluatePosition, searches sibling controllers for type 0x14 (orientation) falling back to pNode->m_qDefaultOrientation if none found, and submits command type 9.
 *   - Modes 3..5 (orientation-driven): evaluates orientation via EvaluateOrientation, optionally pairs with a sibling type 0x8 (position) controller, and submits command type 9.
 * 
 * Compiler Codegen:
 * - Packing SControllerTransformCmd to 13 bytes places qOri (16B) above sCmd (13B) on the 0x30-byte stack frame, and direct pAnimNode->m_pControllers[i] indexing matches MSVC 7.1's exact lea ecx,[edx+ebx] / add ecx,ebx register phase.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
};

struct QuatWXYZ {
    float w, x, y, z;
};

#pragma pack(push, 1)
struct SControllerTransformCmd {
    float m_fWeight;
    Vec3* m_pPosition;
    QuatWXYZ* m_pOrientation;
    bool m_bPositionDriven;
};
#pragma pack(pop)

struct IRenderTarget {
    virtual void V000()=0; virtual void V004()=0; virtual void V008()=0; virtual void V00C()=0;
    virtual void V010()=0; virtual void V014()=0; virtual void V018()=0; virtual void V01C()=0;
    virtual void V020()=0; virtual void V024()=0; virtual void V028()=0; virtual void V02C()=0;
    virtual void V030()=0; virtual void V034()=0; virtual void V038()=0; virtual void V03C()=0;
    virtual void V040()=0; virtual void V044()=0; virtual void V048()=0; virtual void V04C()=0;
    virtual void V050()=0; virtual void V054()=0; virtual void V058()=0; virtual void V05C()=0;
    virtual void V060()=0; virtual void V064()=0; virtual void V068()=0; virtual void V06C()=0;
    virtual void V070()=0; virtual void V074()=0; virtual void V078()=0; virtual void V07C()=0;
    virtual void V080()=0; virtual void V084()=0; virtual void V088()=0; virtual void V08C()=0;
    virtual void V090()=0; virtual void V094()=0; virtual void V098()=0; virtual void V09C()=0;
    virtual void V0A0()=0; virtual void V0A4()=0; virtual void V0A8()=0; virtual void V0AC()=0;
    virtual void V0B0()=0; virtual void V0B4()=0; virtual void V0B8()=0; virtual void V0BC()=0;
    virtual void V0C0()=0; virtual void V0C4()=0; virtual void V0C8()=0; virtual void V0CC()=0;
    virtual void V0D0()=0; virtual void V0D4()=0; virtual void V0D8()=0; virtual void V0DC()=0;
    virtual void V0E0()=0; virtual void V0E4()=0; virtual void V0E8()=0; virtual void V0EC()=0;
    virtual void V0F0()=0; virtual void V0F4()=0; virtual void V0F8()=0; virtual void V0FC()=0;
    virtual void V100()=0; virtual void V104()=0; virtual void V108()=0; virtual void V10C()=0;
    virtual void V110()=0; virtual void V114()=0; virtual void V118()=0; virtual void V11C()=0;
    virtual void V120()=0; virtual void V124()=0; virtual void V128()=0; virtual void V12C()=0;
    virtual void V130()=0; virtual void V134()=0; virtual void V138()=0; virtual void V13C()=0;
    virtual void V140()=0; virtual void V144()=0; virtual void V148()=0; virtual void V14C()=0;
    virtual void V150()=0; virtual void V154()=0; virtual void V158()=0; virtual void V15C()=0;
    virtual void V160()=0; virtual void V164()=0; virtual void V168()=0; virtual void V16C()=0;
    virtual void V170()=0; virtual void V174()=0; virtual void V178()=0; virtual void V17C()=0;
    virtual void V180()=0; virtual void V184()=0; virtual void V188()=0; virtual void V18C()=0;
    virtual void V190()=0; virtual void V194()=0; virtual void V198()=0; virtual void V19C()=0;
    virtual void V1A0()=0; virtual void V1A4()=0; virtual void V1A8()=0; virtual void V1AC()=0;
    virtual void V1B0()=0; virtual void V1B4()=0; virtual void V1B8()=0; virtual void V1BC()=0;
    virtual void V1C0()=0; virtual void V1C4()=0; virtual void V1C8()=0; virtual void V1CC()=0;
    virtual void V1D0()=0; virtual void V1D4()=0; virtual void V1D8()=0; virtual void V1DC()=0;
    virtual void V1E0()=0; virtual void V1E4()=0; virtual void V1E8()=0; virtual void V1EC()=0;
    virtual void V1F0()=0; virtual void V1F4()=0; virtual void V1F8()=0; virtual void V1FC()=0;
    virtual void V200()=0; virtual void V204()=0; virtual void V208()=0; virtual void V20C()=0;
    virtual void V210()=0; virtual void V214()=0; virtual void V218()=0; virtual void V21C()=0;
    virtual void V220()=0; virtual void V224()=0; virtual void V228()=0; virtual void V22C()=0;
    virtual void ApplyTransformCommand(int nType, SControllerTransformCmd* pCmd) = 0;
};

struct CNodeInstance {
    unsigned char m_pad00[0x14];
    QuatWXYZ m_qDefaultOrientation;
    unsigned char m_pad24[0x14];
    IRenderTarget* m_pTarget;
};

struct CAnimNode;

class CAnimController {
public:
    uint32_t m_nType;
    uint16_t m_wNumRows;
    uint16_t m_wTimeStart;
    uint16_t m_wDataStart;
    uint16_t m_wPad0A;
    uint8_t m_nFlags;
    unsigned char m_pad0D[0x3];

    int EvaluatePosition(float fTime, CAnimNode* pAnimNode, Vec3* pOutPos);
    int EvaluateOrientation(float fTime, CAnimNode* pAnimNode, QuatWXYZ* pOutOri);
    void ApplyControllerTransform(CNodeInstance* pNode, CAnimNode* pAnimNode, int nDataOffset, float fWeight);
};

struct CAnimNode {
    unsigned char m_pad00[0x40];
    CAnimController* m_pControllers;
    int m_nControllerCount;
    unsigned char m_pad48[0xc];
    float* m_pKeyData;
};

void CAnimController::ApplyControllerTransform(
    CNodeInstance* pNode, CAnimNode* pAnimNode, int nDataOffset, float fWeight) {
    QuatWXYZ qOri;
    SControllerTransformCmd sCmd;
    Vec3 vPos;

    sCmd.m_fWeight = fWeight;
    sCmd.m_pPosition = NULL;
    sCmd.m_pOrientation = NULL;
    sCmd.m_bPositionDriven = true;

    IRenderTarget* pTarget = pNode->m_pTarget;
    float fTime = pAnimNode->m_pKeyData[m_wDataStart + nDataOffset];

    int nMode = m_nFlags & 0xf;
    if (nMode == 1) {
        return;
    }

    if (nMode == 2) {
        vPos.x = 0.0f;
        vPos.y = 0.0f;
        vPos.z = 0.0f;
        EvaluatePosition(fTime, pAnimNode, &vPos);
        sCmd.m_pPosition = &vPos;
        sCmd.m_bPositionDriven = true;

        qOri.z = 0.0f;
        qOri.y = 0.0f;
        qOri.x = 0.0f;
        qOri.w = 1.0f;
        int bFound = 0;
        for (int i = 0; i < pAnimNode->m_nControllerCount; i++) {
            if (&pAnimNode->m_pControllers[i] != this && pAnimNode->m_pControllers[i].m_nType == 0x14) {
                bFound = pAnimNode->m_pControllers[i].EvaluateOrientation(fTime, pAnimNode, &qOri);
                if (bFound != 0) {
                    break;
                }
            }
        }
        if (!bFound) {
            qOri = pNode->m_qDefaultOrientation;
        }
        sCmd.m_pOrientation = &qOri;
    } else if (nMode == 3 || nMode == 4 || nMode == 5) {
        qOri.z = 0.0f;
        qOri.y = 0.0f;
        qOri.x = 0.0f;
        qOri.w = 1.0f;
        EvaluateOrientation(fTime, pAnimNode, &qOri);
        sCmd.m_pOrientation = &qOri;
        sCmd.m_bPositionDriven = false;

        vPos.x = 0.0f;
        vPos.y = 0.0f;
        vPos.z = 0.0f;
        for (int i = 0; i < pAnimNode->m_nControllerCount; i++) {
            if (&pAnimNode->m_pControllers[i] != this && pAnimNode->m_pControllers[i].m_nType == 8) {
                if (pAnimNode->m_pControllers[i].EvaluatePosition(fTime, pAnimNode, &vPos) != 0) {
                    sCmd.m_pPosition = &vPos;
                    break;
                }
            }
        }
    } else {
        return;
    }

    pTarget->ApplyTransformCommand(9, &sCmd);
}

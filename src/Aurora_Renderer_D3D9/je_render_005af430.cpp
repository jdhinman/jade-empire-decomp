// Function: je_render_005af430
// Address:  0x005af430 (612 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T03:44:46.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005af430
/*
 * Notes:
 * Attaches a newly allocated animation or transform controller to an Aurora scene graph node (CAuroraNode) and synchronizes its initial transform and rendering attributes from a source node. First, it queries pXform->GetTransform(&vPos, &qRot) (vtable +0x0C) into a zeroed CVector and identity CQuaternion (w=1, x=y=z=0), then applies them via virtual SetOrientation (+0xA8) and SetPosition (+0xA4). Next, it switches on nType (0..3) via a 4-entry jump table to allocate the corresponding controller subclass (0x2C bytes for types 0 and 3, 0x3C for type 1, 0x38 for type 2), returning NULL for unsupported types. After attaching the controller via virtual SetController(pCtrl, 1) (+0x98) and copying the mode field at pSrcNode+0x68 along with pSrcNode->GetSubFlag(nFlags), it copies optional float render attributes gated by nFlags bit 0 (virtual getters/setters at +0x1D0..+0x1DC) and bit 1 (+0x114/+0x118), returning the created controller pointer. Useful for modders inspecting Aurora node attachment flags and controller factory sizes.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CVector {
    float x;
    float y;
    float z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;
    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CTransform {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void GetTransform(CVector* pPos, CQuaternion* pRot);
};

struct CAuroraNode;

struct CController {
    uint8_t m_pad[0x2c];
};

struct CController0 : public CController {
    CController0(CAuroraNode* pDst, CAuroraNode* pSrc, CTransform* pXform, uint32_t nFlags);
};

struct CController1 : public CController {
    uint8_t m_extra[0x3c - 0x2c];
    CController1(CAuroraNode* pDst, CAuroraNode* pSrc, CTransform* pXform, uint32_t nFlags);
};

struct CController2 : public CController {
    uint8_t m_extra[0x38 - 0x2c];
    CController2(CAuroraNode* pDst, CAuroraNode* pSrc, CTransform* pXform, uint32_t nFlags);
};

struct CController3 : public CController {
    CController3(CAuroraNode* pDst, CAuroraNode* pSrc, CTransform* pXform, uint32_t nFlags);
};

struct CAuroraNode {
    virtual void Slot000(); virtual void Slot004(); virtual void Slot008(); virtual void Slot00c();
    virtual void Slot010(); virtual void Slot014(); virtual void Slot018(); virtual void Slot01c();
    virtual void Slot020(); virtual void Slot024(); virtual void Slot028(); virtual void Slot02c();
    virtual void Slot030(); virtual void Slot034(); virtual void Slot038(); virtual void Slot03c();
    virtual void Slot040(); virtual void Slot044(); virtual void Slot048(); virtual void Slot04c();
    virtual void Slot050(); virtual void Slot054(); virtual void Slot058(); virtual void Slot05c();
    virtual void Slot060(); virtual void Slot064(); virtual void Slot068(); virtual void Slot06c();
    virtual void Slot070(); virtual void Slot074(); virtual void Slot078(); virtual void Slot07c();
    virtual void Slot080(); virtual void Slot084(); virtual void Slot088(); virtual void Slot08c();
    virtual void Slot090(); virtual void Slot094();
    virtual void SetController(CController* pCtrl, int32_t bFlag);
    virtual void Slot09c(); virtual void Slot0a0();
    virtual CVector SetPosition(CVector vPos);
    virtual CQuaternion SetOrientation(CQuaternion qRot);
    virtual void Slot0ac();
    virtual void Slot0b0(); virtual void Slot0b4(); virtual void Slot0b8(); virtual void Slot0bc();
    virtual void Slot0c0(); virtual void Slot0c4(); virtual void Slot0c8(); virtual void Slot0cc();
    virtual void Slot0d0(); virtual void Slot0d4(); virtual void Slot0d8(); virtual void Slot0dc();
    virtual void Slot0e0(); virtual void Slot0e4(); virtual void Slot0e8(); virtual void Slot0ec();
    virtual void Slot0f0(); virtual void Slot0f4(); virtual void Slot0f8(); virtual void Slot0fc();
    virtual void Slot100(); virtual void Slot104(); virtual void Slot108(); virtual void Slot10c();
    virtual void Slot110();
    virtual void SetFloatC(float fVal);
    virtual float GetFloatC();
    virtual void Slot11c();
    virtual void Slot120(); virtual void Slot124(); virtual void Slot128(); virtual void Slot12c();
    virtual void Slot130(); virtual void Slot134(); virtual void Slot138(); virtual void Slot13c();
    virtual void Slot140(); virtual void Slot144(); virtual void Slot148(); virtual void Slot14c();
    virtual void Slot150(); virtual void Slot154(); virtual void Slot158(); virtual void Slot15c();
    virtual void Slot160(); virtual void Slot164(); virtual void Slot168(); virtual void Slot16c();
    virtual void Slot170(); virtual void Slot174(); virtual void Slot178(); virtual void Slot17c();
    virtual void Slot180(); virtual void Slot184(); virtual void Slot188(); virtual void Slot18c();
    virtual void Slot190(); virtual void Slot194(); virtual void Slot198(); virtual void Slot19c();
    virtual void Slot1a0(); virtual void Slot1a4(); virtual void Slot1a8(); virtual void Slot1ac();
    virtual void Slot1b0(); virtual void Slot1b4(); virtual void Slot1b8(); virtual void Slot1bc();
    virtual void Slot1c0(); virtual void Slot1c4(); virtual void Slot1c8(); virtual void Slot1cc();
    virtual void SetFloatA(float fVal);
    virtual float GetFloatA();
    virtual void SetFloatB(float fVal);
    virtual float GetFloatB(int32_t bFlag);

    uint8_t m_pad0[0x68 - 4];
    int32_t m_n68;

    int32_t GetSubFlag(uint32_t nFlags);
    void SetMode(int32_t nMode, int32_t nSubFlag);
    CController* AttachController(CAuroraNode* pSrcNode, CTransform* pXform, uint32_t nType, uint32_t nFlags);
};

CController* CAuroraNode::AttachController(CAuroraNode* pSrcNode, CTransform* pXform, uint32_t nType, uint32_t nFlags) {
    CVector vPos;
    CQuaternion qRot;
    pXform->GetTransform(&vPos, &qRot);
    SetOrientation(qRot);
    SetPosition(vPos);

    CController* pCtrl;
    switch (nType) {
        case 0:
            pCtrl = new CController0(this, pSrcNode, pXform, nFlags);
            break;
        case 1:
            pCtrl = new CController1(this, pSrcNode, pXform, nFlags);
            break;
        case 2:
            pCtrl = new CController2(this, pSrcNode, pXform, nFlags);
            break;
        case 3:
            pCtrl = new CController3(this, pSrcNode, pXform, nFlags);
            break;
        default:
            return 0;
    }

    SetController(pCtrl, 1);
    SetMode(pSrcNode->m_n68, pSrcNode->GetSubFlag(nFlags));

    if (nFlags & 1) {
        SetFloatA(pSrcNode->GetFloatA());
        SetFloatB(pSrcNode->GetFloatB(1));
    }
    if (nFlags & 2) {
        SetFloatC(pSrcNode->GetFloatC());
    }

    return pCtrl;
}

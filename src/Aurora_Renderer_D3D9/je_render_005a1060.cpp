// Function: je_render_005a1060
// Address:  0x005a1060 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:54:42.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1060
/*
 * Notes:
 * CAuroraModelD3D9::GetNodeWorldTransform (0x005a1060, Aurora_Renderer_D3D9.cpp) retrieves the world-space position and orientation of a named scene node belonging to a rendered D3D9 model instance.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CAuroraModelD3D9* (ECX); takes three stack arguments (ret 0xc): pNodeName (const char* or node identifier passed directly to vtable slot 98 at +0x188), pOutPosition (Vector3*, optional), and pOutOrientation (Quaternion*, optional).
 * - Returns 1 (int) if the requested node was found and transformed, or 0 if FindNode returned NULL.
 * 
 * Struct Offsets and Algorithm:
 * 1. Calls virtual FindNode (vtable +0x188) on this. If NULL is returned, exits immediately with 0.
 * 2. Copies the node's local transform from CAuroraSceneNode: Vector3 m_vLocalPosition at +0x8 (12 bytes) and Quaternion m_qLocalOrientation at +0x14 (16 bytes) into stack locals (0x1c-byte frame).
 * 3. Invokes virtual GetWorldTransform (node vtable +0xc) with pointers to the local Vector3 and Quaternion to compose parent hierarchy transforms into world space in place.
 * 4. Independently null-checks pOutPosition and pOutOrientation before copying the 12-byte Vector3 and 16-byte Quaternion outputs, allowing callers to request either or both components.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) allocates a 0x1c-byte frameless stack area with vPosition at [esp+0x0] and qOrientation at [esp+0xc], emits inline 3-dword and 4-dword struct copies via scalar mov pairs, and schedules the final dword store of qOrientation between the two push instructions for GetWorldTransform.
 */

#include "je_common.h"

class CAuroraSceneNode {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void GetWorldTransform(Vector3* pPosition, Quaternion* pOrientation) = 0;

    uint32_t m_nNodeFlags;
    Vector3 m_vLocalPosition;
    Quaternion m_qLocalOrientation;
};

class CAuroraModelD3D9 {
public:
    virtual void Slot000(); virtual void Slot001(); virtual void Slot002(); virtual void Slot003();
    virtual void Slot004(); virtual void Slot005(); virtual void Slot006(); virtual void Slot007();
    virtual void Slot008(); virtual void Slot009(); virtual void Slot010(); virtual void Slot011();
    virtual void Slot012(); virtual void Slot013(); virtual void Slot014(); virtual void Slot015();
    virtual void Slot016(); virtual void Slot017(); virtual void Slot018(); virtual void Slot019();
    virtual void Slot020(); virtual void Slot021(); virtual void Slot022(); virtual void Slot023();
    virtual void Slot024(); virtual void Slot025(); virtual void Slot026(); virtual void Slot027();
    virtual void Slot028(); virtual void Slot029(); virtual void Slot030(); virtual void Slot031();
    virtual void Slot032(); virtual void Slot033(); virtual void Slot034(); virtual void Slot035();
    virtual void Slot036(); virtual void Slot037(); virtual void Slot038(); virtual void Slot039();
    virtual void Slot040(); virtual void Slot041(); virtual void Slot042(); virtual void Slot043();
    virtual void Slot044(); virtual void Slot045(); virtual void Slot046(); virtual void Slot047();
    virtual void Slot048(); virtual void Slot049(); virtual void Slot050(); virtual void Slot051();
    virtual void Slot052(); virtual void Slot053(); virtual void Slot054(); virtual void Slot055();
    virtual void Slot056(); virtual void Slot057(); virtual void Slot058(); virtual void Slot059();
    virtual void Slot060(); virtual void Slot061(); virtual void Slot062(); virtual void Slot063();
    virtual void Slot064(); virtual void Slot065(); virtual void Slot066(); virtual void Slot067();
    virtual void Slot068(); virtual void Slot069(); virtual void Slot070(); virtual void Slot071();
    virtual void Slot072(); virtual void Slot073(); virtual void Slot074(); virtual void Slot075();
    virtual void Slot076(); virtual void Slot077(); virtual void Slot078(); virtual void Slot079();
    virtual void Slot080(); virtual void Slot081(); virtual void Slot082(); virtual void Slot083();
    virtual void Slot084(); virtual void Slot085(); virtual void Slot086(); virtual void Slot087();
    virtual void Slot088(); virtual void Slot089(); virtual void Slot090(); virtual void Slot091();
    virtual void Slot092(); virtual void Slot093(); virtual void Slot094(); virtual void Slot095();
    virtual void Slot096(); virtual void Slot097();
    virtual CAuroraSceneNode* FindNode(const char* pNodeName);

    int GetNodeWorldTransform(const char* pNodeName, Vector3* pOutPosition, Quaternion* pOutOrientation);
};

int CAuroraModelD3D9::GetNodeWorldTransform(const char* pNodeName, Vector3* pOutPosition, Quaternion* pOutOrientation) {
    CAuroraSceneNode* pNode = FindNode(pNodeName);
    if (!pNode) {
        return 0;
    }

    Vector3 vPosition = pNode->m_vLocalPosition;
    Quaternion qOrientation = pNode->m_qLocalOrientation;

    pNode->GetWorldTransform(&vPosition, &qOrientation);

    if (pOutPosition) {
        *pOutPosition = vPosition;
    }
    if (pOutOrientation) {
        *pOutOrientation = qOrientation;
    }

    return 1;
}

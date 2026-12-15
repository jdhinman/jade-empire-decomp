// Function: je_game_00418e80
// Address:  0x00418e80 (422 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:25:57.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418e80
/*
 * Notes:
 * CSWCameraController::GetHeadPosition(CGameObject* pObject, int bUseCameraHook) computes the world-space head/camera target position for a character or game object in BioWare_GameLogic. It uses __thiscall (this in ECX, unused) with hidden sret Vector3* at [esp+4], CGameObject* pObject at [esp+8], and int bUseCameraHook at [esp+12] (ret 0xC).
 * 
 * Algorithm and virtual dispatch:
 * 1. Initializes local Vector3 vPos(0, 0, 0), identity Quaternion qOrient(w=1, x=0, y=0, z=0), and CExoString sBoneName ("headbone" when bUseCameraHook == 0, else "camerahook").
 * 2. Checks pObject->HasModel() (vtable +0x94), pObject->GetModel() (vtable +0x18), and queries pObject->GetModel()->GetAnimController() (+0xCC)->GetNode(0xFF) (+0x0C)->GetHookTransform(sBoneName.CStr(), &vPos, &qOrient) (+0xE4).
 * 3. If the hook lookup succeeds, invokes GetHookTransform a second time to populate vPos and adds 0.025f to vPos.z.
 * 4. Otherwise falls back to pObject->GetTransform() (vtable +0x74); if non-null, copies the Vector3 at offset +0x04 and adds 1.5f to vPos.z.
 * 5. Copies vPos to the hidden sret buffer, destroys sBoneName under the x86 SEH frame, and returns the sret pointer in EAX.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) tail-merges the final fstp [vPos.z] across both the +0.025f and +1.5f branches and initializes qOrient fields in reverse memory order (+0x24 down to +0x18).
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

class CExoString {
public:
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
    const char* CStr() const;

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class CModelNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual int GetHookTransform(const char* szHookName, Vector3* pPos, Quaternion* pOrient);
};

class CAnimController {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CModelNode* GetNode(int nIndex);
};

class CModelInstance {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CAnimController* GetAnimController();
};

struct CObjectTransform {
    int m_nFlags;
    Vector3 m_vPosition;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CModelInstance* GetModel();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CObjectTransform* GetTransform();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual int HasModel();
};

class CSWCameraController {
public:
    Vector3 GetHeadPosition(CGameObject* pObject, int bUseCameraHook);
};

Vector3 CSWCameraController::GetHeadPosition(CGameObject* pObject, int bUseCameraHook) {
    Vector3 vPos;
    Quaternion qOrient;
    CExoString sBoneName;

    if (!bUseCameraHook) {
        sBoneName = "headbone";
    } else {
        sBoneName = "camerahook";
    }

    if (pObject->HasModel() && pObject->GetModel() &&
        pObject->GetModel()->GetAnimController()->GetNode(0xff)->GetHookTransform(sBoneName.CStr(), &vPos, &qOrient)) {
        pObject->GetModel()->GetAnimController()->GetNode(0xff)->GetHookTransform(sBoneName.CStr(), &vPos, &qOrient);
        vPos.z += 0.025f;
    } else if (pObject->GetTransform()) {
        vPos = pObject->GetTransform()->m_vPosition;
        vPos.z += 1.5f;
    }

    return vPos;
}

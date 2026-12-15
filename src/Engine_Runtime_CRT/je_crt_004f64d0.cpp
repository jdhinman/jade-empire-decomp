// Function: je_crt_004f64d0
// Address:  0x004f64d0 (395 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:01:04.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f64d0
/*
 * Notes:
 * CHookAttachment::GetHookPosition(Vector3* pOutPos) resolves the world-space position of a named model hook on a target client object, using a 2DA table lookup to map the attachment's row index to a hook name.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CHookAttachment* with target object ID m_oidTarget (uint32_t) at +0x28 and 2DA row index m_nHookRow (int32_t) at +0x2c.
 * - pOutPos ([esp+0x50]): optional Vector3* output receiving the resolved hook position when the lookup succeeds.
 * - Globals: g_pClientExoApp (+0xa0 -> m_pInternal->GetObjectById), g_ppTwoDimArrays (C2DAArray* with count at +0x4 and C2DA** data at +0xc, indexed at slot 0x19 / offset +0x64), and g_pExoDebug (+0x8 -> Assert).
 * 
 * Algorithm & Side Effects:
 * - Initializes bResult = 0 and resolves pObject via g_pClientExoApp->GetInternal()->GetObjectById(&m_oidTarget).
 * - If pObject and pObject->GetModel() (vtable +0xcc) are non-null, constructs a local 12-byte CExoString sHookName and a scoped CExoString sCol("Hook"), then queries 2DA table index 0x19 (with bounds-check assert at ../commoninclude\exobase.h line 0x72b) via GetCExoStringEntry(m_nHookRow, sCol, &sHookName).
 * - Initializes default Vector3 vPos (0,0,0) and identity Quaternion qOrient (w=1,x=0,y=0,z=0), queries pObject->GetModel()->GetRenderObject(0xFF) (vtable +0xc) -> GetHookTransform(sHookName.CStr(), &vPos, &qOrient) (vtable +0xe4), and copies vPos to *pOutPos if bResult != 0 and pOutPos != 0.
 * 
 * Codegen Details:
 * - Single-return bResult = 0 allocates ebx = 0 across the function and CSE-reuses ebx for zero checks and EH state stores; force-inlined C2DAArray::GetAt and scoped sCol("Hook") match the 0x34 stack frame, ebp shrink-wrapping, and C++ EH transitions.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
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
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* pszText);
    ~CExoString();
    const char* CStr() const;
};

class CExoDebugInternal {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoDebug {
public:
    uint8_t m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

class C2DA {
public:
    int32_t GetCExoStringEntry(int32_t nRow, const CExoString& sColumn, CExoString* pOutValue);
};

class C2DAArray {
public:
    uint32_t m_nUnknown;
    int32_t m_nNumElements;
    uint32_t m_nArraySize;
    C2DA** m_pElements;

    __forceinline C2DA* GetAt(int32_t nIndex) {
        if (m_nNumElements <= nIndex) {
            g_pExoDebug->m_pInternal->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern C2DAArray** g_ppTwoDimArrays;

class CAuroraRenderObject {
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
    virtual int32_t GetHookTransform(const char* pszHookName, Vector3* pOutPos, Quaternion* pOutOrient);
};

class CAuroraModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAuroraRenderObject* GetRenderObject(int32_t nPart);
};

class CClientObject {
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
    virtual CAuroraModel* GetModel();
};

class CClientExoAppInternal {
public:
    CClientObject* GetObjectById(const uint32_t* pObjectId);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
    CClientExoAppInternal* GetInternal() { return m_pInternal; }
};

extern CClientExoApp* g_pClientExoApp;

class CHookAttachment {
public:
    uint8_t m_pad00[0x28];
    uint32_t m_oidTarget;
    int32_t m_nHookRow;

    int32_t GetHookPosition(Vector3* pOutPos);
};

int32_t CHookAttachment::GetHookPosition(Vector3* pOutPos) {
    int32_t bResult = 0;
    CClientObject* pObject = g_pClientExoApp->GetInternal()->GetObjectById(&m_oidTarget);
    if (pObject != 0 && pObject->GetModel() != 0) {
        CExoString sHookName;
        {
            CExoString sCol("Hook");
            (*g_ppTwoDimArrays)->GetAt(0x19)->GetCExoStringEntry(m_nHookRow, sCol, &sHookName);
        }

        Vector3 vPos;
        Quaternion qOrient;
        bResult = pObject->GetModel()->GetRenderObject(0xFF)->GetHookTransform(sHookName.CStr(), &vPos, &qOrient);
        if (bResult != 0 && pOutPos != 0) {
            *pOutPos = vPos;
        }
    }

    return bResult;
}

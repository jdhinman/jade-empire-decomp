// Function: je_ai_0042d7b0
// Address:  0x0042d7b0 (854 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:27:30.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042d7b0
/*
 * Notes:
 * CClientArea::CClientArea (VA 0x0042D7B0, 854 bytes, AI_Pathing_WalkMesh.cpp) is the default constructor for Jade Empire's 0x358-byte area/world runtime state container (called from je_game_00409670 and je_crt_0040ac40).
 * 
 * Calling Convention & ABI:
 * - MSVC __thiscall constructor: `this` passed in ECX, 0 stack arguments, plain `ret`, returns `this` in EAX.
 * - Preserves EBX (-1), EBP (&m_resMusic at +0x190), ESI (this), EDI (0), and installs an MSVC 7.1 /EHsc SEH frame (`fs:0x0`) with a 0x20-byte local frame and 12 unwind states (0..11) covering the base class, embedded containers/strings, and `operator new` allocation of CCameraController.
 * 
 * Class Layout & Key Offsets:
 * - +0x000..+0x10B: CClientExoBase base class (0x10C bytes, constructed by je_game_0045fb70, EH state 0).
 * - +0x10C: CExoArrayList<void*> m_aList10C (EH state 1); +0x11C: CObjectId m_idArea (initialized to g_InvalidObjectId).
 * - +0x124: CAuroraCamera* m_pCamera (created via je_render_005e14e0("camera"); vtable +0x4C GetClipPlanes, +0x50 SetClipPlanes(fNear, 1000000.0f)).
 * - +0x128: CResRef m_resArea (je_res_00654d20); +0x17C: SCameraTargetInfo m_targetInfo (CExoString + targetId=-1 + flag=1, EH state 2).
 * - +0x190: CResRef m_resMusic (assigned "" via by-value returning je_res_00655210); +0x1A8/+0x1B4: CExoString (EH states 3-4).
 * - +0x1E0: CCameraController* m_pController (0x14 bytes allocated via je_crt_006b27aa, constructed by je_ai_004767d0 under EH state 11).
 * - +0x1F8: CExoLinkedList m_list1F8 (EH state 5); +0x20C: CExoString m_s20C (assigned "" via je_crt_006537b0, EH state 6).
 * - +0x220/+0x2E4: CExoArrayList<void*> (EH states 7-8); +0x2A8: SAreaVector m_aVectors[5] (five 3-float zeroed vectors).
 * - +0x2FC: CResRef m_res2FC; +0x328/+0x334: CExoString (EH states 9-10); scalar fields (+0x120..+0x354) zeroed or set to -1/1.0f/1.
 * 
 * Edge Cases & Invariants:
 * - If operator new returns NULL for CCameraController, the constructor safely stores NULL at +0x1E0 without invoking je_ai_004767d0.
 * - Far clip plane is forced to 1000000.0f (0x49742400) while preserving the camera's queried near clip plane.
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * - Modeling m_idArea (+0x11C) as BioWare's CObjectId wrapper struct with an inline default constructor (`CObjectId() : m_id(g_InvalidObjectId) {}`) and inline `operator=(uint32_t)` is critical: the default constructor emits the initial `mov [esi+0x11c], eax` interleaved with EH state 1, and the inlined `operator=` in the body causes MSVC 7.1's list scheduler to emit `mov DWORD PTR [esi+0x11c], edx` immediately after `mov edx, ds:[g_InvalidObjectId]` before pushing the empty-string argument and loading `&m_s20C` for je_crt_006537b0, yielding a 100% (183/183) exact match.
 */

typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
};

class CResRef {
public:
    int m_nData[4];

    CResRef();
    CResRef operator=(const char* szName);
};

template <typename T>
class CExoArrayList {
public:
    int m_nLength;
    int m_nAllocated;
    T* m_pData;

    CExoArrayList() {
        m_nLength = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
    ~CExoArrayList();
};

class CExoLinkedList {
public:
    void* m_pHead;
    void* m_pTail;
    int m_nCount;

    CExoLinkedList() {
        m_pTail = 0;
        m_pHead = 0;
        m_nCount = 0;
    }
    ~CExoLinkedList();
};

extern uint32_t g_InvalidObjectId;
struct CObjectId {
    uint32_t m_id;
    CObjectId() : m_id(g_InvalidObjectId) {}
    CObjectId& operator=(uint32_t v) {
        m_id = v;
        return *this;
    }
};

class CAuroraCamera {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void GetClipPlanes(float* pNear, float* pFar);
    virtual void SetClipPlanes(float fNear, float fFar);
};

extern CAuroraCamera* CreateCamera(const char* szName);

class CCameraController {
public:
    int m_nData[5];
    CCameraController();
};

class SCameraTargetInfo {
public:
    CExoString m_sName;
    int m_nTargetId;
    int m_nFlag;

    SCameraTargetInfo() {
        m_nTargetId = -1;
        m_nFlag = 1;
    }
    ~SCameraTargetInfo();
};

struct SAreaVector {
    float x, y, z;
    SAreaVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

class CClientExoBase {
public:
    int m_nBaseData[67];
    CClientExoBase();
    ~CClientExoBase();
};

class CClientArea : public CClientExoBase {
public:
    CExoArrayList<void*> m_aList10C;
    int m_nPad118;
    CObjectId m_idArea;
    int m_nField120;
    CAuroraCamera* m_pCamera;
    CResRef m_resArea;
    int m_nField138;
    int m_nField13C;
    int m_nField140;
    int m_nField144;
    int m_nField148;
    int m_nField14C;
    int m_nField150;
    int m_nField154;
    int m_nField158;
    int m_nField15C;
    int m_nField160;
    int m_nField164;
    int m_nPad168;
    int m_nField16C;
    int m_nField170;
    int m_nField174;
    int m_nField178;
    SCameraTargetInfo m_targetInfo;
    CResRef m_resMusic;
    int m_nField1A0;
    int m_nPad1A4;
    CExoString m_s1A8;
    CExoString m_s1B4;
    int m_nField1C0;
    int m_nField1C4;
    int m_nField1C8;
    int m_nField1CC;
    int m_nField1D0;
    int m_nField1D4;
    float m_fField1D8;
    int m_nField1DC;
    CCameraController* m_pController;
    int m_nField1E4;
    int m_nField1E8;
    int m_nField1EC;
    int m_nField1F0;
    int m_nField1F4;
    CExoLinkedList m_list1F8;
    int m_nField204;
    int m_nField208;
    CExoString m_s20C;
    int m_nField218;
    int m_nField21C;
    CExoArrayList<void*> m_aList220;
    int m_nField22C;
    int m_nField230;
    int m_nField234;
    int m_nField238;
    int m_nField23C;
    int m_nPad240[26];
    SAreaVector m_aVectors[5];
    CExoArrayList<void*> m_aList2E4;
    int m_nField2F0;
    int m_nPad2F4;
    int m_nField2F8;
    CResRef m_res2FC;
    int m_nField30C;
    int m_nField310;
    int m_nField314;
    int m_nField318;
    int m_nField31C;
    int m_nField320;
    int m_nField324;
    CExoString m_s328;
    CExoString m_s334;
    int m_nField340;
    int m_nField344;
    int m_nField348;
    int m_nField34C;
    int m_nField350;
    int m_nField354;

    CClientArea();
};

CClientArea::CClientArea()
    {
    m_pCamera = CreateCamera("camera");
    float fNear;
    float fFar;
    m_pCamera->GetClipPlanes(&fNear, &fFar);
    m_pCamera->SetClipPlanes(fNear, 1000000.0f);

    m_nField120 = 0;
    m_nField138 = 0;
    m_nField13C = 0;
    m_nField140 = 0;
    m_nField14C = 0;
    m_nField150 = 0;
    m_nField154 = 0;
    m_nField1C8 = -1;
    m_nField1C4 = -1;
    m_nField1CC = 0;
    m_nField1D0 = 0;
    m_nField1D4 = 0;
    m_fField1D8 = 1.0f;

    m_pController = new CCameraController();

    m_nField16C = 0;
    m_nField170 = 0;
    m_nField174 = 0;
    m_nField178 = 0;
    m_nField158 = 0;
    m_nField15C = 0;
    m_nField160 = 0;
    m_nField164 = 0;

    m_resMusic = "";
    m_nField1DC = -1;
    m_idArea = g_InvalidObjectId;

    m_nField1E4 = 0;
    m_nField218 = 0;
    m_nField204 = 0;
    m_nField208 = 0;
    m_s20C = "";

    m_nField1EC = 0;
    m_nField1F0 = 0;
    m_nField1F4 = 0;
    m_nField1E8 = 0;
    m_nField21C = 0;
    m_nField22C = 0;
    m_nField230 = 0;
    m_nField234 = 0;
    m_nField2F0 = 0;
    m_nField354 = 0;
    m_nField350 = 0;
    m_nField238 = 0;
    m_nField1C0 = 0;
    m_nField30C = 0;
    m_nField310 = 0;
    m_nField314 = 0;
    m_nField318 = 0;
    m_nField23C = 0;
    m_nField31C = 0;
    m_nField320 = 0;
    m_nField340 = 0;
    m_nField344 = 0;
    m_nField348 = 0;
    m_nField34C = 0;
    m_nField144 = -1;
    m_nField2F8 = -1;
    m_nField148 = -1;
    m_nField324 = -1;
    m_nField1A0 = 1;
}

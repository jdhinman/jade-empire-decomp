// Function: je_render_0063a1c0
// Address:  0x0063a1c0 (822 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:15:15.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063a1c0
/*
 * Notes:
 * Subsystem & Purpose: PartEmitter::PartEmitter(MdlNode*) (also modeled as CAurEmitter::CAurEmitter, VA 0x0063a1c0, 822 bytes, 183 instructions, BioWare Aurora Renderer) constructs a particle emitter render part from an MDL node template, initializes its multiple-inheritance base subobjects, default member vectors/quaternions/arrays, resets all emitter runtime fields (inlined PartEmitter::ResetDefaultValues), clears its two tracked smart-reference handles, registers the instance in the global emitter counter, and lazily allocates the shared global particle pool.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX, preserved in ESI and returned in EAX), taking 1 stack argument (void* pOwner / MdlNode*, cleaned via ret 0x4). Uses standard MSVC 7.1 /EHsc SEH prologue (fs:0x0 unwind frame with 8 unwind states 0..7 tracking construction of base classes, smart pointers, arrays, subobject, and operator new[]).
 * 
 * Struct Layout & Callees:
 * - Multiple inheritance: CAurObject / Part base (+0x00, 0x40 bytes, ctor je_render_005a3220) and CAurUpdateListener base (+0x44, secondary vtable written at L18/L20).
 * - Scalar/color/parameter fields: +0x48..+0x68 zeroed floats; +0x6c..+0x74 RGB color defaults (255.0f = 0x437f0000); +0x78..+0x98 three default-zeroed Vector3 fields; +0x9c..+0x11c emitter parameters (0, with +0xe8 and +0x108 = 1.0f, +0x11c = byte 0); +0x124 = 1.0f, +0x128/+0x12c = 10000.0f (0x461c4000).
 * - Spatial & subobject fields: +0x13c..+0x19b eight default-zeroed Vector3 fields; +0x19c/+0x1ac two identity Quaternions (w=1.0f, x=y=z=0.0f); +0x1bc CAurRefPtrA (Clear calls je_render_005ab220); +0x1c0 CAurSimpleArray (12B); +0x1cc CAurEmitterSubObj (0x60B, ctor je_render_005f40d0); +0x22c CAurRefPtrB (Clear removes self from m_pPtr->m_RefList at +0x04 via je_game_0042157e); +0x230 global pool/table pointer; +0x23c CAurInitArray (Init(0) via je_render_00639f80).
 * - Global particle pool: increments g_nEmitterCount, and if g_pParticlePool == NULL, allocates new CParticleEntry[g_nMaxParticles] (stride 0x18 bytes via je_crt_006b27aa operator new + je_ai_004010d0 __ehvec_ctor_iterator).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) Codegen Rationale: Binding CAurRefListB* pList = &m_pPtr->m_RefList before taking the address of pSelf in CAurRefPtrB::Clear() forces ECX to be reserved for pList prior to evaluating &pSelf, placing &pSelf into EDX (lea edx,[esp+0x24]; lea ecx,[eax+0x4]; push edx). That single allocation shifts MSVC 7.1's round-robin scratch register phase (EAX/ECX/EDX) by +1 across the remaining tail, automatically matching L144 (lea eax,[esp+0x24]) and L154..L158 (lea ecx,[eax+eax*2] * 8 for stride-24 array byte size) across all 183/183 instructions.
 */

struct CAurObject {
    unsigned char m_data[0x40];
    CAurObject(void* pOwner);
    virtual ~CAurObject();
};

struct CAurUpdateListener {
    CAurUpdateListener() {}
    virtual ~CAurUpdateListener();
};

struct CAurVector3 {
    float x;
    float y;
    float z;
    CAurVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CAurQuaternion {
    float w;
    float x;
    float y;
    float z;
    CAurQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CAurTargetObjA;
struct CAurRefPtrA {
    CAurTargetObjA* m_pPtr;
    CAurRefPtrA() : m_pPtr(0) {}
    ~CAurRefPtrA();
    void Clear();
};

struct CAurTargetObjA {
    void RemoveRef(CAurRefPtrA* const& pRef);
};

inline void CAurRefPtrA::Clear() {
    if (m_pPtr) {
        CAurRefPtrA* pSelf = this;
        m_pPtr->RemoveRef(pSelf);
    }
    m_pPtr = 0;
}

struct CAurRefPtrB;
struct CAurRefListB {
    void Remove(CAurRefPtrB* const& pRef);
};

struct CAurTargetObjB {
    unsigned char m_pad00[0x04];
    CAurRefListB m_RefList;
};

struct CAurRefPtrB {
    CAurTargetObjB* m_pPtr;
    CAurRefPtrB() : m_pPtr(0) {}
    ~CAurRefPtrB();
    void Clear() {
        if (m_pPtr) {
            CAurRefListB* pList = &m_pPtr->m_RefList;
            CAurRefPtrB* pSelf = this;
            pList->Remove(pSelf);
        }
        m_pPtr = 0;
    }
};

struct CAurSimpleArray {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;
    CAurSimpleArray() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
    ~CAurSimpleArray();
};

struct CAurEmitterSubObj {
    unsigned char m_data[0x60];
    CAurEmitterSubObj();
    ~CAurEmitterSubObj();
};

struct CAurInitArray {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;
    void Init(int32_t nCount);
    CAurInitArray() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
        Init(0);
    }
    ~CAurInitArray();
};

struct CParticleEntry {
    unsigned char m_data[0x18];
    CParticleEntry();
};

extern int32_t g_nEmitterCount;
extern int32_t g_nMaxParticles;
extern CParticleEntry* g_pParticlePool;
extern int32_t g_EmitterGlobalData;

class CAurEmitter : public CAurObject, public CAurUpdateListener {
public:
    float m_fField48;           // +0x48
    float m_fField4C;           // +0x4c
    float m_fField50;           // +0x50
    float m_fField54;           // +0x54
    float m_fField58;           // +0x58
    float m_fField5C;           // +0x5c
    float m_fField60;           // +0x60
    float m_fField64;           // +0x64
    float m_fField68;           // +0x68
    float m_fColorR;            // +0x6c
    float m_fColorG;            // +0x70
    float m_fColorB;            // +0x74
    CAurVector3 m_vInit78;      // +0x78
    CAurVector3 m_vInit84;      // +0x84
    CAurVector3 m_vInit90;      // +0x90
    int32_t m_nField9C;         // +0x9c
    int32_t m_nFieldA0;         // +0xa0
    int32_t m_nFieldA4;         // +0xa4
    int32_t m_nFieldA8;         // +0xa8
    int32_t m_nFieldAC;         // +0xac
    int32_t m_nFieldB0;         // +0xb0
    int32_t m_nFieldB4;         // +0xb4
    int32_t m_nFieldB8;         // +0xb8
    int32_t m_nFieldBC;         // +0xbc
    int32_t m_nFieldC0;         // +0xc0
    int32_t m_nFieldC4;         // +0xc4
    int32_t m_nFieldC8;         // +0xc8
    int32_t m_nFieldCC;         // +0xcc
    int32_t m_nFieldD0;         // +0xd0
    int32_t m_nFieldD4;         // +0xd4
    int32_t m_nFieldD8;         // +0xd8
    int32_t m_nFieldDC;         // +0xdc
    int32_t m_nFieldE0;         // +0xe0
    int32_t m_nFieldE4;         // +0xe4
    float m_fFieldE8;           // +0xe8
    int32_t m_nFieldEC;         // +0xec
    int32_t m_nFieldF0;         // +0xf0
    int32_t m_nFieldF4;         // +0xf4
    int32_t m_nFieldF8;         // +0xf8
    int32_t m_nFieldFC;         // +0xfc
    int32_t m_nField100;        // +0x100
    int32_t m_nField104;        // +0x104
    float m_fField108;          // +0x108
    int32_t m_nField10C;        // +0x10c
    int32_t m_nField110;        // +0x110
    int32_t m_nField114;        // +0x114
    int32_t m_nField118;        // +0x118
    uint8_t m_bField11C;        // +0x11c
    unsigned char m_pad11D[0x07];
    float m_fField124;          // +0x124
    float m_fField128;          // +0x128
    float m_fField12C;          // +0x12c
    unsigned char m_pad130[0x0c];
    CAurVector3 m_vInit13C;     // +0x13c
    CAurVector3 m_vInit148;     // +0x148
    CAurVector3 m_vInit154;     // +0x154
    CAurVector3 m_vInit160;     // +0x160
    CAurVector3 m_vInit16C;     // +0x16c
    CAurVector3 m_vInit178;     // +0x178
    CAurVector3 m_vInit184;     // +0x184
    CAurVector3 m_vInit190;     // +0x190
    CAurQuaternion m_qInit19C;  // +0x19c
    CAurQuaternion m_qInit1AC;  // +0x1ac
    CAurRefPtrA m_pRef1BC;      // +0x1bc
    CAurSimpleArray m_Arr1C0;   // +0x1c0
    CAurEmitterSubObj m_Sub1CC; // +0x1cc
    CAurRefPtrB m_pRef22C;      // +0x22c
    void* m_pGlobalPool;        // +0x230
    unsigned char m_pad234[0x08];
    CAurInitArray m_Arr23C;     // +0x23c

    CAurEmitter(void* pOwner);
    virtual ~CAurEmitter();
};

CAurEmitter::CAurEmitter(void* pOwner) : CAurObject(pOwner) {
    m_fColorR = 255.0f;
    m_fColorG = 255.0f;
    m_fColorB = 255.0f;
    m_fField48 = 0.0f;
    m_fField4C = 0.0f;
    m_fField50 = 0.0f;
    m_fField54 = 0.0f;
    m_fField58 = 0.0f;
    m_fField5C = 0.0f;
    m_fField60 = 0.0f;
    m_fField64 = 0.0f;
    m_fField68 = 0.0f;
    m_nField9C = 0;
    m_nFieldA0 = 0;
    m_nFieldA4 = 0;
    m_nFieldA8 = 0;
    m_nFieldAC = 0;
    m_nFieldB0 = 0;
    m_nFieldB4 = 0;
    m_nFieldB8 = 0;
    m_nFieldBC = 0;
    m_nFieldC0 = 0;
    m_nFieldC4 = 0;
    m_nFieldC8 = 0;
    m_nFieldCC = 0;
    m_nFieldD0 = 0;
    m_nFieldD4 = 0;
    m_nFieldD8 = 0;
    m_nFieldDC = 0;
    m_nFieldE0 = 0;
    m_nFieldE4 = 0;
    m_fFieldE8 = 1.0f;
    m_nFieldEC = 0;
    m_nFieldF0 = 0;
    m_nFieldF4 = 0;
    m_nFieldF8 = 0;
    m_nFieldFC = 0;
    m_nField100 = 0;
    m_nField104 = 0;
    m_fField108 = 1.0f;
    m_nField10C = 0;
    m_nField110 = 0;
    m_nField114 = 0;
    m_nField118 = 0;
    m_bField11C = 0;
    m_fField128 = 10000.0f;
    m_fField12C = 10000.0f;
    m_fField124 = 1.0f;

    m_pRef22C.Clear();
    m_pRef1BC.Clear();

    m_pGlobalPool = &g_EmitterGlobalData;
    g_nEmitterCount++;
    if (!g_pParticlePool) {
        g_pParticlePool = new CParticleEntry[g_nMaxParticles];
    }
}

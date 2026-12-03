// Function: je_game_004f5fe0
// Address:  0x004f5fe0 (542 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:37.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5fe0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall event-dispatch handler (VA 0x004F5FE0, 542 bytes, ret 0x18) on a game actor object. ABI and Stack Layout: Takes three logical parameters totaling 0x18 bytes: uint32_t eventId (+0x08), unused uint32_t (+0x0C), and a 16-byte by-value EventHandle (+0x10) tracked under MSVC /EHsc SEH state 0 so its destructor runs unconditionally at exit (transition 0 -> -1) right after handle.ReleasePayload(). The 0x18-byte local frame holds two 12-byte BioString12 instances: scriptName (-0x24, SEH state 1) and an implicit temporary constructed from the script column string literal (-0x18, SEH state 2). Struct Offsets on GameActor (this in ESI): +0x008 m_nObjectId (passed to ScriptVM::RunScript), +0x2E8 m_bActive (guard checked on entry and cleared to 0 after processing event type 0xA), +0x2EC m_nTableRowId (lookup key for the resource table), +0x300 m_pModel (vtable +0x0C retrieves AnimController* for channel 0xFF), +0x30C m_audioState (embedded subobject updated via SetState(1)), and +0x398 m_bUsePrimaryAnim (selects primary vs fallback animation check). External Offsets & Vtables: AssertSystem +0x08 holds AssertLogger* (logs line 0x4A5 / 1189 if AcquirePayload() returns null); AnimController vtable +0x24 checks HasAnim(name, 0, 0) and vtable +0x18 plays PlayAnim(name, 1.0f, 1, 0, -1.0f, 0) with tail-merged dispatch; ResourceSystem +0x00 holds TableManager* (GetTable()); ScriptSystem +0x9C holds ScriptVM*. Codegen & Edge Cases: Hoisting TableLookup* before the implicit BioString12 temporary forces MSVC 7.1 to preserve pTable in EDI (shrink-wrapped around the lookup block) and payload in EBP; inline GetVM() and GetObjectId() reproduce exact register scheduling for RunScript. If payload->m_wEventType != 0xA, animation, table lookup, audio update, and script execution are skipped while payload->Destroy() and FreeMemory(payload) still execute; if m_pModel or its 0xFF controller is null, only animation playback is skipped.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t m_pad00;
    uint32_t m_pad04;
    AssertLogger *m_pLogger;
};

struct EventPayload {
    uint16_t m_wEventType;
    void Destroy();
};

struct EventHandle {
    uint32_t m_data[4];
    EventPayload *AcquirePayload();
    void ReleasePayload();
    ~EventHandle();
};

struct AnimController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void PlayAnim(const char *name, float speed, int32_t loop, int32_t unk1, float blend, int32_t unk2);
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual int32_t HasAnim(const char *name, int32_t unk1, int32_t unk2);
};

struct ModelComponent {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual AnimController *GetAnimController(int32_t channel);
};

struct BioString12 {
    uint32_t m_data[3];
    BioString12();
    BioString12(const char *str);
    ~BioString12();
    int32_t HasContent();
};

struct TableLookup {
    void GetStringValue(uint32_t rowId, const BioString12 &colName, BioString12 &outValue);
};

struct TableManager {
    TableLookup *GetTable();
};

struct ResourceSystem {
    TableManager *m_pTableMgr;
};

struct ScriptVM {
    void RunScript(const BioString12 &scriptName, uint32_t objectId, int32_t flag);
};

struct ScriptSystem {
    uint8_t m_pad00[0x9c];
    ScriptVM *m_pVM;
    ScriptVM *GetVM() { return m_pVM; }
};

struct AudioState {
    void SetState(int32_t value);
};

extern "C" void FreeMemory(void *ptr);
extern AssertSystem *g_pAssertSystem;
extern uint32_t g_nExpectedEventId;
extern ResourceSystem *g_pResourceSystem;
extern ScriptSystem *g_pScriptSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];
extern const char g_szAnimPrimary[];
extern const char g_szAnimFallback[];
extern const char g_szScriptColumn[];

struct GameActor {
    uint8_t m_pad00[0x8];
    uint32_t m_nObjectId;
    uint8_t m_pad0c[0x2dc];
    uint32_t m_bActive;
    uint32_t m_nTableRowId;
    uint8_t m_pad2f0[0x10];
    ModelComponent *m_pModel;
    uint8_t m_pad304[0x8];
    AudioState m_audioState;
    uint8_t m_pad30d[0x8b];
    uint32_t m_bUsePrimaryAnim;

    uint32_t GetObjectId() const { return m_nObjectId; }
    void sub_004f5fe0(uint32_t eventId, uint32_t unusedArg, EventHandle handle);
};

void GameActor::sub_004f5fe0(uint32_t eventId, uint32_t unusedArg, EventHandle handle) {
    if (m_bActive != 0 && eventId == g_nExpectedEventId) {
        EventPayload *payload = handle.AcquirePayload();
        if (payload == 0) {
            g_pAssertSystem->m_pLogger->Report(0x4a5, g_szAssertFile, g_szAssertExpr);
        }
        if (payload->m_wEventType == 0xa) {
            if (m_pModel != 0 && m_pModel->GetAnimController(0xff) != 0) {
                if (m_bUsePrimaryAnim != 0 && m_pModel->GetAnimController(0xff)->HasAnim(g_szAnimPrimary, 0, 0) == 0) {
                    m_pModel->GetAnimController(0xff)->PlayAnim(g_szAnimPrimary, 1.0f, 1, 0, -1.0f, 0);
                } else if (m_pModel->GetAnimController(0xff)->HasAnim(g_szAnimFallback, 0, 0) == 0) {
                    m_pModel->GetAnimController(0xff)->PlayAnim(g_szAnimFallback, 1.0f, 1, 0, -1.0f, 0);
                }
            }
            BioString12 scriptName;
            TableLookup *pTable = g_pResourceSystem->m_pTableMgr->GetTable();
            pTable->GetStringValue(m_nTableRowId, g_szScriptColumn, scriptName);
            m_audioState.SetState(1);
            if (scriptName.HasContent() != 0) {
                g_pScriptSystem->GetVM()->RunScript(scriptName, GetObjectId(), 1);
            }
            m_bActive = 0;
        }
        payload->Destroy();
        FreeMemory(payload);
    }
    handle.ReleasePayload();
}

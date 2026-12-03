// Function: je_game_0047a5f0
// Address:  0x0047a5f0 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T14:08:17.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a5f0
/*
 * Notes:
 * NWScript virtual machine CopyEngineStructure implementation at 0x0047a5f0 (BioWare_GameLogic.cpp) responsible for cloning engine-defined opaque script structures when copied on the VM stack or stored in variables. Dispatches on the engine structure type ID (arg0): type 0 allocates a 0x100-byte CEffect via 0x0050f480(0) and copies the source via 0x0050fc60(pSrc, 0); type 2 allocates a 0x1c-byte location/talent structure via 0x004784c0() and copies via 0x004784e0(pSrc); type 1 allocates a 0x34-byte CEvent via 0x00478f90() and copies via 0x00479220(pSrc). Any unknown structure type returns NULL. Modders adding or inspecting custom NWScript engine structure types can reference these exact type IDs (0=effect, 1=event, 2=location) and their allocation sizes (0x100, 0x34, 0x1c).
 */

struct CEffect {
    int32_t m_data[64];
    CEffect(int32_t nFlag);
    void Copy(CEffect* pSrc, int32_t nFlag);
};

struct CLoc {
    int32_t m_data[7];
    CLoc();
    void Copy(CLoc* pSrc);
};

struct CEvent {
    int32_t m_data[13];
    CEvent();
    void Copy(CEvent* pSrc);
};

struct CScriptBridge {
    void* CopyEngineStructure(int32_t nType, void* pSrc);
};

void* CScriptBridge::CopyEngineStructure(int32_t nType, void* pSrc) {
    if (nType == 0) {
        CEffect* pNew = new CEffect(0);
        pNew->Copy((CEffect*)pSrc, 0);
        return pNew;
    }
    if (nType == 2) {
        CLoc* pNew = new CLoc();
        pNew->Copy((CLoc*)pSrc);
        return pNew;
    }
    if (nType == 1) {
        CEvent* pNew = new CEvent();
        pNew->Copy((CEvent*)pSrc);
        return pNew;
    }
    return 0;
}

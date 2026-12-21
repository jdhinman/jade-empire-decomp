// Function: je_game_0048aff0
// Address:  0x0048aff0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T02:03:24.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048aff0
/*
 * Notes:
 * BioWare_GameLogic/vmachinecommands.cpp helper for the GetOceanWaveOffsets scripting command. It operates on the engine application singleton at ds:0x76C924: offset +0x9C is the virtual machine, +0xA0 is the action/parameter queue manager. The VM's Pop reads an integer wave index into the local wave slot; failure returns -100. The queue manager's Pick returns a node whose +0x1C8 field points to an offset source object. Virtual slot +0x9C of that source fills four int pointers (x, y, z, w). The switch selects x/y/z/w for wave indices 0..3; any other value logs an error through the log singleton at ds:0x76C588 (+8 is the log object) with source line 0x3DF4, file vmachinecommands.cpp, and sets the selected value to zero. Finally VM Push of the selected value returns 0 on success and -99 on failure. The volatile qualifier on the selected value reproduces the target's memory-backed local and stack layout.
 */

#include "je_common.h"

struct CVirtualMachine {
    int Pop(int* pValue);
    int Push(int nValue);
};

struct COffsetSource {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void GetOffsets(int* pA, int* pB, int* pC, int* pD);
};

struct CNode {
    char pad000[0x1c8];
    COffsetSource* m_pSource;
};

struct CQueue {
    CNode* Pick();
};

struct CErrorLog {
    void Log(int nLine, const char* pFile, const char* pMessage);
};

struct CLogGlobal {
    char pad000[8];
    CErrorLog* m_pLog;
};

struct CLogicMgr {
    char pad000[0x9c];
    CVirtualMachine* m_pVM;
    CQueue* m_pQueue;
};

extern CLogicMgr* dword_76C924;
extern CLogGlobal* dword_76C588;

int __stdcall sub_48AFF0(int a1, int a2)
{
    CVirtualMachine* pVM = dword_76C924->m_pVM;
    int wave;
    if (!pVM->Pop(&wave))
        return -100;

    CNode* pNode = dword_76C924->m_pQueue->Pick();
    int x, y, z, w;
    pNode->m_pSource->GetOffsets(&x, &y, &z, &w);

    volatile int value;
    switch (wave) {
    case 0:
        value = x;
        break;
    case 1:
        value = y;
        break;
    case 2:
        value = z;
        break;
    case 3:
        value = w;
        break;
    default:
        if (wave >= 4)
            dword_76C588->m_pLog->Log(0x3df4, ".\\vmachinecommands.cpp",
                "Invalid wave passed in to GetOceanWaveOffsets scripting command");
        value = 0;
        break;
    }
    return pVM->Push(value) ? 0 : -99;
}

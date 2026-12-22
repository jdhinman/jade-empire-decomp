// Function: je_game_0048b630
// Address:  0x0048b630 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T14:01:50.300Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b630
/*
 * Notes:
 * Scripting command GetOceanWaveDirY in BioWare_GameLogic (vmachinecommands.cpp). It pops an integer wave index from the script virtual machine stack via the engine singleton at 0x76c924 (+0x9c VM pointer); if the stack pop fails the command returns -100 (0xffffff9c) without touching the queue. On success it picks the current node from the queue at +0xa0, reaches the node's offset source at +0x1c8, and calls virtual slot +0xa8 through the vtable to obtain four 32-bit values (the Y direction offsets for the four ocean wave entries). A four-way switch on the wave index selects slot 0..3; an out-of-range index takes the default branch and, when >= 4, logs an assertion at line 0x3f29 in vmachinecommands.cpp with the message about an invalid wave, then falls back to zero. Finally the selected value is pushed back onto the VM stack via the float push helper (type tag 4) on the same VM object; the return is 0 on success and -99 on failure. The call convention is two stack arguments with callee cleanup (ret 0x8) and a 0x18-byte local frame holding the four outputs and the selected value.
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
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void GetDirs(int* pA, int* pB, int* pC, int* pD);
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

int __stdcall sub_48B630(int a1, int a2)
{
    CVirtualMachine* pVM = dword_76C924->m_pVM;
    int wave;
    if (!pVM->Pop(&wave))
        return -100;

    CNode* pNode = dword_76C924->m_pQueue->Pick();
    int x, y, z, w;
    pNode->m_pSource->GetDirs(&x, &y, &z, &w);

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
            dword_76C588->m_pLog->Log(0x3f29, ".\\\\vmachinecommands.cpp",
                "Invalid wave passed in to GetOceanWaveDirY scripting command");
        value = 0;
        break;
    }
    return pVM->Push(value) ? 0 : -99;
}

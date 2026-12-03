// Function: je_game_0048adf0
// Address:  0x0048adf0 (1085 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:14:40.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048adf0
/*
 * Notes:
 * sub_0048adf0 (BioWare_GameLogic.cpp) is an NWScript virtual machine command handler (__thiscall with two unused stack arguments, commandId and numParams, cleaned via ret 0x8) in Jade Empire: Special Edition. It reads the VM pointer from the global application manager at offset +0x9c and pops a 32-bit integer selector index via StackPopInteger (je_crt_006948f0); on stack underflow it immediately returns VM error -100 (0xffffff9c). On success, it loads the server application pointer at global+0xa0, calls GetInternal (je_game_004246d0), dereferences the target subsystem interface pointer at offset +0x1c8, and invokes virtual method index 38 (vtable+0x98) to populate four 32-bit floating-point out-parameters (val0..val3) on the stack ([esp+0xc] through [esp+0x18]). A 4-case jump-table switch on index copies the chosen float into the local float slot at [esp+0x4]; using float instead of int32_t explains why MSVC .NET 2003 keeps the selected value in stack slot [esp+0x4] and copies it with 32-bit GPR moves rather than allocating a callee-saved register. For out-of-range indices, the default path checks index >= 4 (cmp eax, 4; jl), invoking the error/assertion reporter at global+0x8 with line/code 0x3d93 (15763) and two diagnostic strings while silently treating negative indices without logging, then zeroes the result (0.0f) in both default cases. Finally, it pushes the selected float via StackPushFloat (je_crt_006949c0) and converts the boolean status branchlessly (neg/sbb/and 0x63/add -99) to return 0 on success or -99 (0xffffff9d) on push failure.
 */

#include "je_common.h"

struct IVirtualMachine {
    int32_t StackPopInteger(int32_t* outValue);
    int32_t StackPushFloat(float value);
};

struct ITargetObject {
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad0A(); virtual void Pad0B();
    virtual void Pad0C(); virtual void Pad0D(); virtual void Pad0E(); virtual void Pad0F();
    virtual void Pad10(); virtual void Pad11(); virtual void Pad12(); virtual void Pad13();
    virtual void Pad14(); virtual void Pad15(); virtual void Pad16(); virtual void Pad17();
    virtual void Pad18(); virtual void Pad19(); virtual void Pad1A(); virtual void Pad1B();
    virtual void Pad1C(); virtual void Pad1D(); virtual void Pad1E(); virtual void Pad1F();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25();
    virtual void GetValues(float& v0, float& v1, float& v2, float& v3);
};

struct IServerInternal {
    uint8_t pad_000[0x1c8];
    ITargetObject* target;
    ITargetObject* GetTarget() { return target; }
};

struct IServerApp {
    IServerInternal* GetInternal();
};

struct IErrorLogger {
    void ReportError(int32_t code, const char* file, const char* msg);
};

struct CAppGlobal {
    uint8_t pad_00[0x08];
    IErrorLogger* logger;
    uint8_t pad_0c[0x90];
    IVirtualMachine* vm;
    IServerApp* server;
};

extern CAppGlobal* g_pApp;

class CVirtualMachineCommands {
public:
    int32_t sub_0048adf0(int32_t commandId, int32_t numParams);
};

int32_t CVirtualMachineCommands::sub_0048adf0(int32_t commandId, int32_t numParams) {
    IVirtualMachine* vm = g_pApp->vm;
    int32_t index;
    if (!vm->StackPopInteger(&index)) {
        return -100;
    }
    float val0, val1, val2, val3;
    g_pApp->server->GetInternal()->GetTarget()->GetValues(val0, val1, val2, val3);
    float result;
    switch (index) {
    case 0:
        result = val0;
        break;
    case 1:
        result = val1;
        break;
    case 2:
        result = val2;
        break;
    case 3:
        result = val3;
        break;
    default:
        if (index >= 4) {
            g_pApp->logger->ReportError(0x3d93, "file", "msg");
        }
        result = 0.0f;
        break;
    }
    return vm->StackPushFloat(result) ? 0 : -99;
}

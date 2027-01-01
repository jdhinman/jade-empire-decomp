// Function: je_game_0048aee0
// Address:  0x0048aee0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:07:17.135Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048aee0
/*
 * Notes:
 * Script command handler at 0x0048aee0 sets one component of a four-float scene parameter on the active area object. It reads the current four floats through virtual slot +0x98, pops an integer selector and a float replacement from the VM stack, overwrites component 0..3, and writes the quartet back through virtual slot +0xc0. Stack underflow returns -100. Selectors above 3 log an assertion at source line 0x3dc8 but still write the unmodified quartet back. Negative selectors skip the assert. The VM pointer is cached in ESI for both stack pops. Modders changing the component count must update the getter twin at 0x0048adf0 and this setter together.
 */

#include "je_common.h"

struct IVirtualMachine {
    int32_t StackPopInteger(int32_t* outValue);
    int32_t StackPopFloat(float* outValue);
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
    virtual void Pad27(); virtual void Pad28(); virtual void Pad29();
    virtual void Pad2A(); virtual void Pad2B(); virtual void Pad2C(); virtual void Pad2D();
    virtual void Pad2E(); virtual void Pad2F();
    virtual void SetValues(float v0, float v1, float v2, float v3);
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
    int32_t sub_0048aee0(int32_t commandId, int32_t numParams);
};

int32_t CVirtualMachineCommands::sub_0048aee0(int32_t commandId, int32_t numParams) {
    IVirtualMachine* vm = g_pApp->vm;
    float val0, val1, val2, val3;
    g_pApp->server->GetInternal()->GetTarget()->GetValues(val0, val1, val2, val3);
    int32_t index;
    if (!vm->StackPopInteger(&index)) {
        return -100;
    }
    float value;
    if (!vm->StackPopFloat(&value)) {
        return -100;
    }
    switch (index) {
    case 0:
        val0 = value;
        break;
    case 1:
        val1 = value;
        break;
    case 2:
        val2 = value;
        break;
    case 3:
        val3 = value;
        break;
    default:
        if (index >= 4) {
            g_pApp->logger->ReportError(0x3dc8, "file", "msg");
        }
        break;
    }
    g_pApp->server->GetInternal()->GetTarget()->SetValues(val0, val1, val2, val3);
    return 0;
}

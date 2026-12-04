// Function: je_res_00659c90
// Address:  0x00659c90 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:56:32.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659c90
/*
 * Notes:
 * je_res_00659c90 is a frameless __thiscall validator for a resource header in Resource_Scripting.cpp. It operates on a Resource object whose +0x04 field is a file handle and whose +0x1c slot receives a 32-byte header. Sequence: (1) Reset -> SetFilePointer(handle,0,NULL,FILE_BEGIN); (2) Read(buf=this+0x1c, count=1, elemSize=0x20) returning bytes read; (3) if not exactly 32 bytes, log via *(global+8)->Log(0x253, msg, 0) and return 0; (4) if *(uint32_t*)(this+0x1c) != 0x204b4c54 ('TLK ') log via same logger with 0x262 and return 0; (5) else return 1. Caller je_res_0065ac30 uses result as success gate. Offsets: this+0x1c header buffer; global at module scope dereferenced twice for logger. No stack frame, no CRT. Useful for modding: validates TLK resource magic before parsing.
 */

extern "C" void* g_resScripting = 0;

struct ResObj {
    void Reset();
    int Read(void* buf, int count, int size);
};

struct LogObj {
    void Log(int line, void* msg, int zero);
};

static const char kMsg1[] = "x";
static const char kMsg2[] = "y";

int __fastcall je_res_00659c90(void* thisptr)
{
    ResObj* esi = (ResObj*)thisptr;
    esi->Reset();
    char* edi = (char*)esi + 0x1c;
    int r = esi->Read(edi, 1, 0x20);
    if (r != 0x20)
    {
        void* g = g_resScripting;
        LogObj* o = *(LogObj**)((char*)g + 0x8);
        o->Log(0x253, (void*)kMsg1, 0);
        return 0;
    }
    if (*(int*)edi != (int)0x204b4c54)
    {
        void* g = g_resScripting;
        LogObj* o = *(LogObj**)((char*)g + 0x8);
        o->Log(0x262, (void*)kMsg2, 0);
        return 0;
    }
    return 1;
}

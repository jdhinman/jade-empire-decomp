// Function: je_render_005b9f10
// Address:  0x005b9f10 (544 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:40:03.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9f10
/*
 * Notes:
 * Aurora ASCII MDL node controller parser (0x005b9f10, 544 bytes) in Aurora_Renderer_D3D9.cpp. Dispatched by the ASCII model line router (0x005bdbb0) when parsing physics/dynamic node blocks, passing the current text line (`pLine`) alongside pointers to the node controller descriptor array (`this+0x40`), controller key array (`this+0x4c`), and controller float data array (`this+0x54`). Extracts the leading keyword token via 0x005b6600 and performs case-insensitive comparisons (0x006b56cc) across three independent scalar controller families: `m_fFrictionMultiplier` (controller ID 0x4c / 76, keyword lengths 21/24/30), `m_fAccuracyMultiplier` (controller ID 0x44 / 68, keyword lengths 21/24/30), and `m_fGravityMultiplier` (controller ID 0x48 / 72, keyword lengths 20/23/29). Each group supports static values (0x005b7fd0), linearly keyed tracks (`*key`, 0x005b97e0), and cubic Bezier keyed tracks (`*bezierkey`, 0x005b9aa0) with an unbounded key count sentinel (-1), advancing `pLine` past the matched keyword before parsing numeric payloads. After checking all three physics multipliers, delegates unconditionally to `ParseBaseNodeControllers` (0x005b9d10) to handle standard `position`, `orientation`, and `scale` tracks; MSVC tail-duplicates this final call into all three branches of the gravity controller `if`/`else if` chain. Modders authoring custom ASCII MDL assets can use these exact keyword names and controller IDs (0x44, 0x48, 0x4c) to animate cloth or physics behavior per node.
 */

extern "C" {
char* GetLineToken(const char* pLine);
int CompareToken(const char* szExpected, const char* szToken);
void ParseScalarController(const char* szName, const char* pRest, void* pControllers, void* pControllerKeys, void* pControllerData, int nControllerId, int nDataCount);
void ParseKeyedController(const char* szName, const char* pRest, void* pControllers, void* pControllerKeys, void* pControllerData, int nControllerId, int nDataCount);
void ParseBezierController(const char* szName, const char* pRest, void* pControllers, void* pControllerKeys, void* pControllerData, int nControllerId, int nDataCount);
void ParseBaseNodeControllers(const char* pLine, void* pControllers, void* pControllerKeys, void* pControllerData);
}

void ParsePhysicsNodeControllers(const char* pLine, void* pControllers, void* pControllerKeys, void* pControllerData) {
    if (CompareToken("m_fFrictionMultiplier", GetLineToken(pLine)) == 0) {
        ParseScalarController(GetLineToken(pLine), pLine + 0x15, pControllers, pControllerKeys, pControllerData, 0x4c, -1);
    } else if (CompareToken("m_fFrictionMultiplierkey", GetLineToken(pLine)) == 0) {
        ParseKeyedController(GetLineToken(pLine), pLine + 0x18, pControllers, pControllerKeys, pControllerData, 0x4c, -1);
    } else if (CompareToken("m_fFrictionMultiplierbezierkey", GetLineToken(pLine)) == 0) {
        ParseBezierController(GetLineToken(pLine), pLine + 0x1e, pControllers, pControllerKeys, pControllerData, 0x4c, -1);
    }

    if (CompareToken("m_fAccuracyMultiplier", GetLineToken(pLine)) == 0) {
        ParseScalarController(GetLineToken(pLine), pLine + 0x15, pControllers, pControllerKeys, pControllerData, 0x44, -1);
    } else if (CompareToken("m_fAccuracyMultiplierkey", GetLineToken(pLine)) == 0) {
        ParseKeyedController(GetLineToken(pLine), pLine + 0x18, pControllers, pControllerKeys, pControllerData, 0x44, -1);
    } else if (CompareToken("m_fAccuracyMultiplierbezierkey", GetLineToken(pLine)) == 0) {
        ParseBezierController(GetLineToken(pLine), pLine + 0x1e, pControllers, pControllerKeys, pControllerData, 0x44, -1);
    }

    if (CompareToken("m_fGravityMultiplier", GetLineToken(pLine)) == 0) {
        ParseScalarController(GetLineToken(pLine), pLine + 0x14, pControllers, pControllerKeys, pControllerData, 0x48, -1);
    } else if (CompareToken("m_fGravityMultiplierkey", GetLineToken(pLine)) == 0) {
        ParseKeyedController(GetLineToken(pLine), pLine + 0x17, pControllers, pControllerKeys, pControllerData, 0x48, -1);
    } else if (CompareToken("m_fGravityMultiplierbezierkey", GetLineToken(pLine)) == 0) {
        ParseBezierController(GetLineToken(pLine), pLine + 0x1d, pControllers, pControllerKeys, pControllerData, 0x48, -1);
    }

    ParseBaseNodeControllers(pLine, pControllers, pControllerKeys, pControllerData);
}

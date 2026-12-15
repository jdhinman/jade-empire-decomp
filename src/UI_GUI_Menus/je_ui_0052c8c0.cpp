// Function: je_ui_0052c8c0
// Address:  0x0052c8c0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:53.071Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c8c0
/*
 * Notes:
 * Executes the currently selected in-game GUI quick-slot action by forwarding the global selected slot index to the main quick-slot dispatch routine in cguiingameloop.cpp.
 * 
 * Role and subsystem: Part of the in-game HUD and GUI menu loop (UI_GUI_Menus.cpp / cguiingameloop.cpp). Invoked from the input/command dispatch layer when the player activates the currently highlighted quick-slot entry without supplying an explicit slot index.
 * 
 * Parameters and globals: Takes no parameters and returns void. Reads the 32-bit global integer g_nSelectedQuickSlot (VA 0x0076cbd8), which holds the active quick-slot index (expected range 0..8).
 * 
 * Algorithm and side effects: Loads g_nSelectedQuickSlot into eax, pushes it as the sole stack argument, and invokes ExecuteQuickSlotAction (VA 0x0052be60). The callee validates the index against [0, 9) with debug assertions referencing .\cguiingameloop.cpp lines 777 and 778, looks up the corresponding 48-byte slot descriptor entry in the static table at 0x0075b658, and switches on the action code to dispatch the associated gameplay or UI command.
 * 
 * Compiler codegen: Because the callee uses callee-cleanup (__stdcall / ret 4) while this zero-argument wrapper uses __cdecl (ret), MSVC 7.1 cannot emit a tail-call jmp and instead emits a direct 4-instruction sequence (mov eax, ds:[g_nSelectedQuickSlot]; push eax; call ExecuteQuickSlotAction; ret) with zero stack frame overhead.
 */

extern int g_nSelectedQuickSlot;

void __stdcall ExecuteQuickSlotAction(int nSlot);

void ExecuteSelectedQuickSlot() {
    ExecuteQuickSlotAction(g_nSelectedQuickSlot);
}

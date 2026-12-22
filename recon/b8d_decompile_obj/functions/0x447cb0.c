// rea decompile_all
// name: FUN_00447cb0
// address: 0x447cb0
// body: available
// range: 0x447cb0-0x447d10 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00447cb0(int param_1)

{
  short sVar1;
  int in_ECX;
  
  sVar1 = *(short *)(*(int *)(param_1 + 0x2c) + 4);
  if (((sVar1 == 0x3e9) || (sVar1 == 0x45f)) || (sVar1 == 0x462)) {
    FUN_004086f0("MINE_EXPLOSION",0x3f800000);
    FUN_00447d20();
    FUN_00429b00(*(undefined4 *)(*(int *)(in_ECX + 0x70) + 0x174));
    *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
  }
  return;
}


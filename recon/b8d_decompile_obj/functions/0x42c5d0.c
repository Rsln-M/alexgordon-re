// rea decompile_all
// name: FUN_0042c5d0
// address: 0x42c5d0
// body: available
// range: 0x42c5d0-0x42c657 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c5d0(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_1 + 0xc);
  if (*(uint *)(param_1 + 0x10) < uVar2) {
    FUN_005c393c();
  }
  while( true ) {
    uVar1 = *(uint *)(param_1 + 0x10);
    if (uVar1 < *(uint *)(param_1 + 0xc)) {
      FUN_005c393c();
    }
    if (param_1 == -8) {
      FUN_005c393c();
    }
    if (uVar2 == uVar1) break;
    if (param_1 == -8) {
      FUN_005c393c();
    }
    if (*(uint *)(param_1 + 0x10) <= uVar2) {
      FUN_005c393c();
    }
    FUN_0042c060();
    if (*(uint *)(param_1 + 0x10) <= uVar2) {
      FUN_005c393c();
    }
    uVar2 = uVar2 + 4;
  }
  FUN_00431710(*(undefined4 *)(param_1 + 0x18));
  return;
}


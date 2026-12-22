// rea decompile_all
// name: FUN_00459090
// address: 0x459090
// body: available
// range: 0x459090-0x4590f4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00459090(int param_1)

{
  int iVar1;
  int in_ECX;
  
  if ((*(short *)(*(int *)(param_1 + 0x2c) + 4) == 0x3e9) && (*(char *)(in_ECX + 0x218) == '\0')) {
    *(undefined1 *)(in_ECX + 0x218) = 1;
    FUN_0040e840(in_ECX,0,0);
    iVar1 = *(int *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c);
    if (iVar1 != 0) {
      *(undefined4 *)(iVar1 + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
      *(undefined4 *)(iVar1 + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
    }
    FUN_004086f0("CHECKPOINT",0x3f800000);
  }
  return;
}


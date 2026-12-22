// rea decompile_all
// name: FUN_0042c770
// address: 0x42c770
// body: available
// range: 0x42c770-0x42c7f5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c770(int *param_1,undefined4 param_2,int param_3,int param_4)

{
  uint uVar1;
  int in_EAX;
  int iVar2;
  
  uVar1 = *(uint *)(in_EAX + 4);
  if ((uVar1 == 0) || ((int)(*(uint *)(in_EAX + 8) - uVar1) >> 2 == 0)) {
    iVar2 = 0;
  }
  else {
    if (*(uint *)(in_EAX + 8) < uVar1) {
      FUN_005c393c();
    }
    if ((param_3 == 0) || (param_3 != in_EAX)) {
      FUN_005c393c();
    }
    iVar2 = (int)(param_4 - uVar1) >> 2;
  }
  FUN_0042c800(param_3,param_4);
  uVar1 = *(uint *)(in_EAX + 4);
  if (*(uint *)(in_EAX + 8) < uVar1) {
    FUN_005c393c();
  }
  uVar1 = uVar1 + iVar2 * 4;
  if ((*(uint *)(in_EAX + 8) < uVar1) || (uVar1 < *(uint *)(in_EAX + 4))) {
    FUN_005c393c();
  }
  param_1[1] = uVar1;
  *param_1 = in_EAX;
  return;
}


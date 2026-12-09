// rea decompile_all
// name: FUN_00448240
// address: 0x448240
// body: available
// range: 0x448240-0x448320 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_00448240(undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_e [2];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e3cf6;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_00428ec0(DAT_006245e0 ^ (uint)(auStack_e + -0xe));
  param_1[0x74] = 0;
  param_1[0x75] = 0;
  *(undefined2 *)(param_1 + 0x78) = 0;
  *(undefined2 *)((int)param_1 + 0x1e2) = 0;
  *param_1 = cPressUnit::vftable;
  param_1[0x80] = 0;
  param_1[0x7f] = 0;
  local_4 = 1;
  *(undefined2 *)(param_1 + 0x7b) = 0;
  *(undefined2 *)((int)param_1 + 0x1ee) = 0;
  *(undefined2 *)(param_1 + 0x79) = 1000;
  *(undefined2 *)((int)param_1 + 0x1e6) = 1000;
  uVar2 = DAT_0062f24c;
  *(undefined2 *)(param_1 + 0x7a) = 0;
  *(undefined2 *)((int)param_1 + 0x1ea) = 0;
  *(undefined1 *)((int)param_1 + 0x1f2) = 0;
  *(undefined2 *)(param_1 + 0x1b) = 0x200;
  iVar1 = FUN_004969f0(uVar2,"PRESS_BACK");
  if (iVar1 == 0) {
    param_1[0x7f] = 0;
  }
  else {
    uVar2 = FUN_004967f0();
    param_1[0x7f] = uVar2;
  }
  ExceptionList = local_c;
  return param_1;
}


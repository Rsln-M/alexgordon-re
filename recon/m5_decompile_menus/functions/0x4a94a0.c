// rea decompile_all
// name: FUN_004a94a0
// address: 0x4a94a0
// body: available
// range: 0x4a94a0-0x4a9622 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a94a0(undefined4 param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  int in_ECX;
  uint in_stack_00000018;
  uint in_stack_0000001c;
  void *local_c;
  undefined1 *puStack_8;
  int local_4;
  
  puStack_8 = &LAB_005eb283;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  local_4 = 0;
  iVar1 = FUN_004283b0();
  if (((iVar1 == 0) && (10 < in_stack_00000018)) && (in_stack_00000018 == 0xb)) {
    FUN_0047ff00();
  }
  else {
    iVar1 = FUN_004283b0();
    if (((iVar1 == 0) && (10 < in_stack_00000018)) && (in_stack_00000018 == 0xb)) {
      if (*(char *)(in_ECX + 0x2c8) == '\0') {
        FUN_0047ff00();
      }
      else {
        iVar1 = FUN_005c324a();
        local_4._0_1_ = 1;
        if (iVar1 == 0) {
          piVar2 = (int *)0x0;
        }
        else {
          FUN_00403890("dlgGame");
          piVar2 = (int *)FUN_004a1000();
        }
        local_4 = (uint)local_4._1_3_ << 8;
        (**(code **)(*piVar2 + 0x130))();
      }
    }
  }
  if (0xf < in_stack_0000001c) {
    _free(param_2);
  }
  ExceptionList = local_c;
  return;
}


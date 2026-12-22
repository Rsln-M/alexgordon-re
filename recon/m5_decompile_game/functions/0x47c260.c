// rea decompile_all
// name: FUN_0047c260
// address: 0x47c260
// body: available
// range: 0x47c260-0x47c34c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047c260(undefined4 param_1,void *param_2)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  uint in_stack_00000018;
  uint in_stack_0000001c;
  undefined4 local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005eabc8;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  local_4 = 0;
  cVar1 = (**(code **)(*(int *)(in_ECX + 0x18) + 0x58))
                    (DAT_006245e0 ^ (int)register0x00000010 - 0x14U);
  if (cVar1 == '\0') {
    iVar2 = FUN_004283b0();
    if (((iVar2 == 0) && (6 < in_stack_00000018)) && (in_stack_00000018 == 7)) {
      FUN_004789e0(in_ECX + -0x88,0xf);
    }
  }
  else {
    iVar2 = FUN_004283b0();
    if (((iVar2 == 0) && (6 < in_stack_00000018)) && (in_stack_00000018 == 7)) {
      FUN_00487060();
    }
  }
  if (0xf < in_stack_0000001c) {
    _free(param_2);
  }
  ExceptionList = local_c;
  return;
}


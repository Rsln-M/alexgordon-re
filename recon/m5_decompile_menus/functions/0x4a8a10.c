// rea decompile_all
// name: FUN_004a8a10
// address: 0x4a8a10
// body: available
// range: 0x4a8a10-0x4a8b77 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a8a10(undefined4 param_1,void *param_2)

{
  uint uVar1;
  int iVar2;
  int in_ECX;
  uint in_stack_00000018;
  uint in_stack_0000001c;
  undefined1 auStackY_a0 [128];
  undefined4 uVar3;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005e2a88;
  local_c = ExceptionList;
  uVar1 = DAT_006245e0 ^ (uint)(auStackY_a0 + 0x88);
  ExceptionList = &local_c;
  local_4 = 0;
  iVar2 = FUN_004283b0(uVar1);
  if (((iVar2 == 0) && (6 < in_stack_00000018)) && (in_stack_00000018 == 7)) {
    iVar2 = *(int *)(in_ECX + 0x1454);
    *(undefined1 *)(in_ECX + 0x15a8) = 1;
    if ((*(int *)(iVar2 + 0x25c) != 2) && (*(int *)(iVar2 + 0x25c) != 3)) {
      FUN_00427b70();
      *(undefined4 *)(iVar2 + 0x25c) = 2;
      *(undefined4 *)(iVar2 + 0x260) = 0;
    }
  }
  else {
    iVar2 = FUN_004283b0(uVar1);
    if (((iVar2 == 0) && (6 < in_stack_00000018)) && (in_stack_00000018 == 7)) {
      uVar3 = 2;
    }
    else {
      iVar2 = FUN_004283b0(uVar1);
      if (((iVar2 != 0) || (in_stack_00000018 < 9)) || (in_stack_00000018 != 9)) goto LAB_004a8b4f;
      FUN_004a6740();
      uVar3 = 0xc;
    }
    FUN_0047ff00(uVar3);
  }
LAB_004a8b4f:
  if (0xf < in_stack_0000001c) {
    _free(param_2);
  }
  ExceptionList = local_c;
  return;
}


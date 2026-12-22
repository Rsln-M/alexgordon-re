// rea decompile_all
// name: FUN_004a8c70
// address: 0x4a8c70
// body: available
// range: 0x4a8c70-0x4a8d99 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a8c70(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005ea9fb;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_0049f5f0();
  if ((*(int *)(in_ECX + 0x1508) == 3) && (iVar1 = FUN_004a8f30(), iVar1 != 0)) {
    if (*(int *)(in_ECX + 0x14d8) != 0) {
      *(undefined1 *)(*(int *)(in_ECX + 0x14d8) + 0x1c4) = 0;
      *(undefined4 *)(in_ECX + 0x14d8) = 0;
    }
    if (*(char *)(iVar1 + 0x1c6) == '\0') {
      *(int *)(in_ECX + 0x14d8) = iVar1;
      *(undefined1 *)(iVar1 + 0x1c4) = 1;
      ExceptionList = local_c;
      return;
    }
    if (*(char *)(iVar1 + 0x1c8) != '\0') {
      iVar2 = FUN_0047e4f0();
      if ((*(uint *)(iVar2 + 0x24) <= (uint)*(byte *)(iVar1 + 0x1c0)) &&
         (iVar2 = FUN_0047e4f0(), *(uint *)(iVar2 + 0x34) < (uint)*(byte *)(iVar1 + 0x1c1))) {
        ExceptionList = local_c;
        return;
      }
      iVar1 = FUN_005c324a();
      local_4 = 0;
      if (iVar1 == 0) {
        piVar3 = (int *)0x0;
      }
      else {
        FUN_00403890("dlgNotStar");
        piVar3 = (int *)FUN_0049e890();
      }
      local_4 = 0xffffffff;
      (**(code **)(*piVar3 + 0x130))();
    }
  }
  ExceptionList = local_c;
  return;
}


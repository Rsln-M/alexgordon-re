// rea decompile_all
// name: FUN_004a8da0
// address: 0x4a8da0
// body: available
// range: 0x4a8da0-0x4a8f2c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a8da0(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005eb2ab;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_0049f680();
  if (*(int *)(in_ECX + 0x1508) != 3) {
    ExceptionList = local_c;
    return;
  }
  iVar3 = FUN_004a8f30();
  if (iVar3 == 0) {
    ExceptionList = local_c;
    return;
  }
  if (*(int *)(in_ECX + 0x14d8) == 0) {
    ExceptionList = local_c;
    return;
  }
  if ((iVar3 == *(int *)(in_ECX + 0x14d8)) && (*(int *)(in_ECX + 0x161c) == 0)) {
    if ((*(char *)(iVar3 + 0x1c2) == '\0') ||
       (bVar1 = *(byte *)(iVar3 + 0x1c1), bVar2 = *(byte *)(iVar3 + 0x1c0), iVar4 = FUN_0047e4f0(),
       *(char *)(iVar4 + 0x44 + ((uint)bVar1 + (uint)bVar2 * 0x14) * 8) != '\0')) {
      bVar1 = *(byte *)(iVar3 + 0x1c0);
      iVar4 = FUN_0047e4f0();
      *(uint *)(iVar4 + 0x20) = (uint)bVar1;
      bVar1 = *(byte *)(iVar3 + 0x1c1);
      iVar3 = FUN_0047e4f0();
      *(uint *)(iVar3 + 0x28) = (uint)bVar1;
      FUN_004a6e00();
      FUN_004a9130();
    }
    else {
      iVar4 = FUN_0047e4f0();
      if ((int)(uint)*(byte *)(iVar3 + 0x1c2) <= *(int *)(iVar4 + 0x38)) {
        *(int *)(in_ECX + 0x161c) = iVar3;
        iVar3 = FUN_005c324a();
        piVar5 = (int *)0x0;
        local_4 = 0;
        if (iVar3 != 0) {
          FUN_00403890("dlgBuyLevel");
          piVar5 = (int *)FUN_0049fa70();
        }
        local_4 = 0xffffffff;
        (**(code **)(*piVar5 + 0x130))();
        *(undefined1 *)(in_ECX + 0x1506) = 1;
      }
    }
  }
  *(undefined1 *)(*(int *)(in_ECX + 0x14d8) + 0x1c4) = 0;
  *(undefined4 *)(in_ECX + 0x14d8) = 0;
  ExceptionList = local_c;
  return;
}


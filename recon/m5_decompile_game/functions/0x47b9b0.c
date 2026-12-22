// rea decompile_all
// name: FUN_0047b9b0
// address: 0x47b9b0
// body: available
// range: 0x47b9b0-0x47bb5e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047b9b0(void)

{
  uint *puVar1;
  int iVar2;
  int *piVar3;
  byte bVar4;
  int in_ECX;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005eaf3b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  iVar2 = 0;
  *(undefined4 *)(in_ECX + 0x148c) = 0x1e;
  *(undefined4 *)(in_ECX + 0x1488) = 0;
  if (*(int *)(in_ECX + 0x1514) == 4) {
    iVar2 = 10;
  }
  if (*(int *)(in_ECX + 0x1514) == 1) {
    iVar2 = iVar2 + 10;
  }
  if (*(int *)(in_ECX + 0x14a4) < *(int *)(in_ECX + 0x104)) {
    *(int *)(in_ECX + 0x1488) = 0x1e - iVar2;
  }
  else {
    *(int *)(in_ECX + 0x1488) =
         (int)ROUND(((float)(0x1e - iVar2) * (float)*(int *)(in_ECX + 0x104)) /
                    (float)*(int *)(in_ECX + 0x14a4));
  }
  iVar2 = 0;
  if (0 < *(int *)(in_ECX + 0x1488)) {
    do {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      puVar1 = (uint *)(DAT_0062f8c0 + 0x48 +
                       (*(int *)(DAT_0062f8c0 + 0x30) + *(int *)(DAT_0062f8c0 + 0x28) * 0x14) * 8);
      bVar4 = (byte)iVar2;
      iVar2 = iVar2 + 1;
      *puVar1 = *puVar1 | 1 << (bVar4 & 0x1f);
    } while (iVar2 < *(int *)(in_ECX + 0x1488));
  }
  FUN_0047b8a0();
  iVar2 = FUN_005c324a();
  local_4 = 0;
  if (iVar2 == 0) {
    piVar3 = (int *)0x0;
  }
  else {
    FUN_00403ad0("dlgBonusComplete",0x10);
    piVar3 = (int *)FUN_004a2290(iVar2);
  }
  local_4 = 0xffffffff;
  (**(code **)(*piVar3 + 0x130))();
  ExceptionList = local_c;
  return;
}


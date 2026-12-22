// rea decompile_all
// name: FUN_0047da00
// address: 0x47da00
// body: available
// range: 0x47da00-0x47dabc inclusive
// range: 0x47dac0-0x47db34 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047da00(undefined4 param_1,char *param_2)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined1 auStack_42 [14];
  undefined1 local_34 [4];
  void *local_30;
  undefined4 local_20;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005e5428;
  local_14 = ExceptionList;
  uVar2 = DAT_006245e0 ^ (uint)(auStack_42 + -6);
  ExceptionList = &local_14;
  FUN_004af570(0xff,0x80);
  FUN_004d2810(uVar2);
  FUN_004d2800();
  local_1c = 0xf;
  local_20 = 0;
  local_30 = (void *)((uint)local_30 & 0xffffff00);
  pcVar3 = param_2;
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(param_2,(int)pcVar3 - (int)(param_2 + 1));
  uVar11 = 0xffffffff;
  uVar10 = 0xffffffff;
  uVar9 = 0;
  uVar8 = 1;
  uVar7 = 0;
  local_c = 0;
  uVar6 = 0;
  uVar4 = FUN_005de530(0,0,1,0,0xffffffff,0xffffffff);
  uVar5 = FUN_005de530(uVar4);
  FUN_004d3fa0(local_34,uVar5,uVar4,uVar6,uVar7,uVar8,uVar9,uVar10,uVar11);
  if (0xf < local_1c) {
    _free(local_30);
  }
  ExceptionList = local_14;
  return;
}


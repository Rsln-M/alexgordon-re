// rea decompile_all
// name: FUN_0047f2f0
// address: 0x47f2f0
// body: available
// range: 0x47f2f0-0x47f4d5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_0047f2f0(undefined4 *param_1)

{
  int iVar1;
  undefined1 auStack_7c [4];
  undefined1 local_78;
  int iStack_6c;
  FILE *local_48 [2];
  void *local_40;
  undefined4 local_30;
  uint local_2c;
  void *local_24;
  uint local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005ea526;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_00508f10();
  *param_1 = Sexy::GameApp::vftable;
  param_1[1] = Sexy::GameApp::vftable;
  param_1[0x1a2] = 0;
  param_1[0x1a3] = 0;
  param_1[0x1a4] = 0;
  local_4 = 1;
  iStack_6c = 0x47f359;
  _memset(param_1 + 399,0,0x44);
  param_1[0x18e] = 0;
  param_1[0x1a0] = 0;
  FUN_0048a5d0();
  local_48[0] = (FILE *)auStack_7c;
  local_78 = 0;
  FUN_00403ad0("Arcade",6);
  FUN_0048d6d0();
  *(undefined1 *)(param_1 + 0x16a) = 0;
  *(undefined1 *)((int)param_1 + 0x5c3) = 1;
  if ((param_1[0x1a2] == 0) || ((int)(param_1[0x1a3] - param_1[0x1a2]) >> 2 == 0)) {
    FUN_005c393c();
  }
  iVar1 = *(int *)param_1[0x1a2];
  param_1[0x30] = *(undefined4 *)(iVar1 + 0x60);
  param_1[0x31] = *(undefined4 *)(iVar1 + 100);
  iStack_6c = 0x47f3e3;
  FUN_00403990();
  iStack_6c = 0x47f3f8;
  FUN_00403990();
  FUN_00480850();
  local_4._0_1_ = 2;
  iStack_6c = 0x47f41d;
  FUN_00480900();
  local_4 = CONCAT31(local_4._1_3_,3);
  iStack_6c = 0x47f431;
  FUN_00403990();
  if (0xf < local_2c) {
    _free(local_40);
  }
  local_4 = CONCAT31(local_4._1_3_,1);
  local_2c = 0xf;
  local_30 = 0;
  local_40 = (void *)((uint)local_40 & 0xffffff00);
  if (0xf < local_10) {
    _free(local_24);
  }
  iStack_6c = 0x47f480;
  FUN_00403990();
  FUN_00526620();
  iStack_6c = 0x47f499;
  _fopen_s(local_48,"test.map","rb");
  if (local_48[0] != (FILE *)0x0) {
    _fclose(local_48[0]);
    FUN_00403ad0();
  }
  ExceptionList = local_c;
  return param_1;
}


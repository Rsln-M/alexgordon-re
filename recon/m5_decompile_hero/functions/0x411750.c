// rea decompile_all
// name: FUN_00411750
// address: 0x411750
// body: available
// range: 0x411750-0x411954 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00411750(undefined4 *param_1)

{
  uint uVar1;
  undefined1 auStackY_a4 [128];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005e2e74;
  local_c = ExceptionList;
  uVar1 = DAT_006245e0 ^ (uint)(auStackY_a4 + 0x88);
  ExceptionList = &local_c;
  *param_1 = cHero::vftable;
  local_4 = 10;
  FUN_004125b0(uVar1);
  local_4._0_1_ = 9;
  if ((*(int *)(DAT_0062f224 + 0x4b4) != 0) && ((int *)param_1[0x420] != (int *)0x0)) {
    (**(code **)(*(int *)param_1[0x420] + 4))();
    param_1[0x420] = 0;
  }
  local_4 = CONCAT31(local_4._1_3_,8);
  if ((*(int *)(DAT_0062f224 + 0x4b4) != 0) && ((int *)param_1[0x41e] != (int *)0x0)) {
    (**(code **)(*(int *)param_1[0x41e] + 4))();
    param_1[0x41e] = 0;
  }
  if (0xf < (uint)param_1[0x418]) {
    _free((void *)param_1[0x413]);
  }
  param_1[0x418] = 0xf;
  param_1[0x417] = 0;
  *(undefined1 *)(param_1 + 0x413) = 0;
  if (0xf < (uint)param_1[0x40e]) {
    _free((void *)param_1[0x409]);
  }
  param_1[0x40e] = 0xf;
  param_1[0x40d] = 0;
  *(undefined1 *)(param_1 + 0x409) = 0;
  if (0xf < (uint)param_1[0x404]) {
    _free((void *)param_1[0x3ff]);
  }
  param_1[0x404] = 0xf;
  param_1[0x403] = 0;
  *(undefined1 *)(param_1 + 0x3ff) = 0;
  if (0xf < (uint)param_1[0x3fa]) {
    _free((void *)param_1[0x3f5]);
  }
  param_1[0x3fa] = 0xf;
  param_1[0x3f9] = 0;
  *(undefined1 *)(param_1 + 0x3f5) = 0;
  if (0xf < (uint)param_1[0x3f0]) {
    _free((void *)param_1[0x3eb]);
  }
  param_1[0x3f0] = 0xf;
  param_1[0x3ef] = 0;
  *(undefined1 *)(param_1 + 0x3eb) = 0;
  if (0xf < (uint)param_1[0x3e6]) {
    _free((void *)param_1[0x3e1]);
  }
  param_1[0x3e6] = 0xf;
  param_1[0x3e5] = 0;
  *(undefined1 *)(param_1 + 0x3e1) = 0;
  if (0xf < (uint)param_1[0x3dc]) {
    _free((void *)param_1[0x3d7]);
  }
  param_1[0x3dc] = 0xf;
  param_1[0x3db] = 0;
  *(undefined1 *)(param_1 + 0x3d7) = 0;
  if (0xf < (uint)param_1[0x3d2]) {
    _free((void *)param_1[0x3cd]);
  }
  param_1[0x3d2] = 0xf;
  param_1[0x3d1] = 0;
  *(undefined1 *)(param_1 + 0x3cd) = 0;
  param_1[0x1d] = cProto::vftable;
  *param_1 = cInstance::vftable;
  ExceptionList = local_c;
  return;
}


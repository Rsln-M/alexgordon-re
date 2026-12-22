// rea decompile_all
// name: FUN_004a9170
// address: 0x4a9170
// body: available
// range: 0x4a9170-0x4a93db inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_004a9170(undefined4 *param_1,undefined1 param_2,void *param_3)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  uint in_stack_00000020;
  undefined1 in_stack_00000024;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005ea9c6;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  local_4 = 0;
  FUN_00403990(&param_2,0,0xffffffff);
  FUN_0049f320();
  local_4._0_1_ = 1;
  *param_1 = Sexy::CShopMenu::vftable;
  param_1[0x22] = Sexy::CShopMenu::vftable;
  puVar2 = param_1 + 0x29;
  iVar3 = 3;
  do {
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2[7] = 0;
    puVar2[8] = 0;
    puVar2[9] = 0;
    puVar2[10] = 0;
    puVar2[0xb] = 0;
    puVar2[0xf] = 0;
    puVar2[0xc] = 0;
    puVar2[0xd] = 0;
    puVar2[0xe] = 0;
    puVar2[0x10] = 0;
    puVar2[0x11] = 0;
    puVar2[0x12] = 0;
    puVar2[0x13] = 0;
    puVar2[0x14] = 0;
    puVar2[0x15] = 0xffffffff;
    puVar2[0x16] = 0;
    puVar2[0x17] = 0;
    puVar2 = puVar2 + 0x18;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  FUN_0047eda0();
  FUN_00403ad0("txt_scores",10);
  uVar1 = FUN_0048db00();
  param_1[0x28] = uVar1;
  iVar3 = FUN_005c324a();
  local_4._0_1_ = 2;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_0047ea30();
  }
  local_4 = CONCAT31(local_4._1_3_,1);
  param_1[0x8a] = uVar1;
  FUN_0045b370();
  iVar3 = 0;
  do {
    FUN_004aa6e0();
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    FUN_004aa560();
    iVar3 = iVar3 + 1;
  } while (iVar3 < 4);
  FUN_004a9630();
  param_1[0x89] = 0;
  param_1[0xcc] = 0;
  param_1[0xcd] = 0;
  param_1[0xcf] = 0;
  param_1[0xce] = 0;
  param_1[0xd0] = 0;
  param_1[0xd1] = 0;
  param_1[0xd2] = 0;
  puVar2 = (undefined4 *)FUN_005c324a();
  local_4 = CONCAT31(local_4._1_3_,3);
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    *puVar2 = cParticleSystem::vftable;
    FUN_004315e0();
  }
  param_1[0xd3] = puVar2;
  *(undefined1 *)(param_1 + 0xd4) = in_stack_00000024;
  if (0xf < in_stack_00000020) {
    _free(param_3);
  }
  ExceptionList = local_c;
  return param_1;
}


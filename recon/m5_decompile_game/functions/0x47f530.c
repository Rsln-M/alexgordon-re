// rea decompile_all
// name: FUN_0047f530
// address: 0x47f530
// body: available
// range: 0x47f530-0x47f76b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047f530(void)

{
  void *pvVar1;
  uint uVar2;
  undefined4 *in_ECX;
  undefined4 *puVar3;
  undefined1 auStackY_c8 [128];
  void *pvStack_28;
  undefined1 uStack_24;
  undefined4 uStack_18;
  uint uStack_14;
  void *pvStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005e97be;
  local_c = ExceptionList;
  uVar2 = DAT_006245e0 ^ (uint)(auStackY_c8 + 0x8c);
  ExceptionList = &local_c;
  *in_ECX = Sexy::GameApp::vftable;
  in_ECX[1] = Sexy::GameApp::vftable;
  local_4 = 1;
  FUN_0048d8d0(uVar2);
  FUN_0048a680();
  FUN_00480710();
  puVar3 = &DAT_0062b830;
  do {
    _free((void *)*puVar3);
    pvVar1 = DAT_0062f24c;
    puVar3 = puVar3 + 1;
  } while ((int)puVar3 < 0x62b980);
  if (DAT_0062f24c != (void *)0x0) {
    func_0x00497090(DAT_0062f24c);
    _free(*(void **)((int)pvVar1 + 4));
    *(undefined4 *)((int)pvVar1 + 4) = 0;
    _free(pvVar1);
    DAT_0062f24c = (void *)0x0;
  }
  pvVar1 = DAT_0062f238;
  if (DAT_0062f238 != (void *)0x0) {
    func_0x0047f770();
    _free(pvVar1);
  }
  if (in_ECX[0x18e] != 0) {
    (**(code **)(*(int *)in_ECX[200] + 0x10))(in_ECX[0x18e]);
    if ((undefined4 *)in_ECX[0x18e] != (undefined4 *)0x0) {
      (*(code *)**(undefined4 **)in_ECX[0x18e])(1);
    }
    in_ECX[0x18e] = 0;
  }
  if (((*(char *)((int)in_ECX + 0x343) == '\0') != (bool)DAT_006273a6) && (DAT_0062f8b8 != 0)) {
    DAT_006273a6 = *(char *)((int)in_ECX + 0x343) == '\0';
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    *(char *)(DAT_0062f8c0 + 0x1c) = DAT_006273a6;
  }
  pvVar1 = DAT_0062b828;
  if (DAT_0062b828 != (void *)0x0) {
    FUN_00480d90(DAT_0062b828);
    _free(pvVar1);
  }
  FUN_00495240();
  FUN_00495570();
  FUN_00495620();
  if (DAT_0062dc50 != (void *)0x0) {
    _free(DAT_0062dc50);
    DAT_0062dc50 = (void *)0x0;
    DAT_0062dc4c = 0;
  }
  pvStack_10 = (void *)0xf;
  uStack_14 = 0;
  uStack_24 = 0;
  FUN_00403ad0(&PTR_006002d4,0);
  local_4 = CONCAT31(local_4._1_3_,2);
  (**(code **)(*(int *)in_ECX[0x18b] + 0x18))(&pvStack_28);
  if (0xf < uStack_14) {
    _free(pvStack_28);
  }
  uStack_14 = 0xf;
  uStack_18 = 0;
  pvStack_28 = (void *)((uint)pvStack_28 & 0xffffff00);
  if (_DAT_0062b980 != (HCURSOR)0x0) {
    DestroyCursor(_DAT_0062b980);
  }
  if ((void *)in_ECX[0x1a2] != (void *)0x0) {
    _free((void *)in_ECX[0x1a2]);
  }
  in_ECX[0x1a2] = 0;
  in_ECX[0x1a3] = 0;
  in_ECX[0x1a4] = 0;
  puStack_8 = (undefined1 *)0xffffffff;
  FUN_00509f70();
  ExceptionList = pvStack_10;
  return;
}


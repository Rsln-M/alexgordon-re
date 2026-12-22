// rea decompile_all
// name: FUN_004a98f0
// address: 0x4a98f0
// body: available
// range: 0x4a98f0-0x4a9ce4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a98f0(void)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int in_ECX;
  undefined1 auStack_a8 [8];
  undefined4 uStack_a0;
  int iStack_9c;
  undefined4 uStack_98;
  int *piStack_94;
  undefined1 **ppuStack_90;
  int *piStack_8c;
  int iStack_88;
  uint uStack_84;
  undefined1 *local_70;
  int local_6c [3];
  float fStack_60;
  float fStack_5c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005eb2db;
  local_14 = ExceptionList;
  uStack_84 = DAT_006245e0 ^ (uint)(local_6c + -5);
  ExceptionList = &local_14;
  iStack_88 = 0x4a9924;
  FUN_0049f4a0();
  if (*(int *)(*(int *)(DAT_0062f224 + 0x638) + 0x88) == 3) {
    if (DAT_0062f8bc == 0) {
      iStack_88 = 0x4a994a;
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      iStack_88 = 0x4a995f;
      FUN_005c393c();
    }
    if (*(char *)(DAT_0062f8c0 + 0x689) == '\0') {
      iStack_88 = 0x1a4;
      piStack_8c = (int *)0x4a997c;
      local_6c[0] = FUN_005c324a();
      local_c = 0;
      if (local_6c[0] == 0) {
        piVar6 = (int *)0x0;
      }
      else {
        iStack_88 = 0;
        piStack_8c = (int *)0x70;
        local_70 = auStack_a8;
        FUN_00403890("dlgShopTutorial");
        piVar6 = (int *)FUN_0049e890();
      }
      local_c = 0xffffffff;
      iStack_88 = 0x4a99c5;
      (**(code **)(*piVar6 + 0x130))();
      if (DAT_0062f8bc == 0) {
        iStack_88 = 0x4a99d3;
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        iStack_88 = 0x4a99e9;
        FUN_005c393c();
      }
      *(undefined1 *)(DAT_0062f8c0 + 0x689) = 1;
    }
  }
  if (*(int *)(in_ECX + 0x330) != 0) {
    iStack_88 = 0x4a9a3d;
    FUN_004aa4c0();
    if (*(int *)(in_ECX + 0x330) == 1) {
      if (*(int *)(in_ECX + 0x340) < *(int *)(in_ECX + 0x344)) {
        if (*(int *)(in_ECX + 0x348) < 1) {
          iVar2 = *(int *)(*(int *)(in_ECX + 0x334) * 0x60 + 0xb8 + in_ECX);
          iStack_88 = 0;
          fStack_60 = (float)(*(int *)(iVar2 + 0x28) / 2 + *(int *)(iVar2 + 0x20));
          ppuStack_90 = &local_70;
          piStack_8c = local_6c + 1;
          fStack_5c = (float)(*(int *)(iVar2 + 0x2c) / 2 + *(int *)(iVar2 + 0x24));
          piStack_94 = local_6c;
          uStack_98 = 0;
          local_6c[1] = 0x42280000;
          iStack_9c = in_ECX + 0x2b0;
          local_6c[2] = 0x41d00000;
          local_6c[0] = -1;
          local_70 = (undefined1 *)0x0;
          uStack_a0 = 0x4a9c23;
          iStack_88 = FUN_0047e7b0();
          piStack_8c = (int *)0x4a9c2f;
          FUN_0042c690();
          iVar2 = *(int *)(in_ECX + 0x338);
          iVar3 = *(int *)(in_ECX + 0x33c);
          iVar4 = *(int *)(in_ECX + 0x340);
          iVar5 = *(int *)(in_ECX + 0x344);
          *(undefined4 *)(in_ECX + 0x348) = 5;
          iStack_88 = 0x4a9c62;
          iVar7 = FUN_0047e4f0();
          *(int *)(iVar7 + 0x2c) = ((iVar3 - iVar2) * iVar4) / iVar5 + iVar2;
          iStack_88 = 0x4a9c6c;
          FUN_004a9630();
        }
        else {
          *(int *)(in_ECX + 0x348) = *(int *)(in_ECX + 0x348) + -1;
        }
      }
      else {
        if (DAT_0062f8bc == 0) {
          iStack_88 = 0x4a9c7c;
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          iStack_88 = 0x4a9c92;
          FUN_005c393c();
        }
        *(undefined4 *)(DAT_0062f8c0 + 0x34) = *(undefined4 *)(in_ECX + 0x33c);
        iStack_88 = 0x4a9ca8;
        FUN_004a9630();
        *(undefined4 *)(in_ECX + 0x330) = 2;
      }
    }
    else if ((*(int *)(in_ECX + 0x330) == 2) &&
            (*(int *)(in_ECX + 0x344) + 0x46 < *(int *)(in_ECX + 0x340))) {
      iVar2 = *(int *)(in_ECX + 0x334) * 0x60 + 0xa4 + in_ECX;
      if (-1 < *(int *)(iVar2 + 0x54)) {
        *(undefined4 *)(*(int *)(iVar2 + *(int *)(iVar2 + 0x54) * 4) + 0x70) = 0;
        iStack_88 = 0;
        piStack_8c = (int *)0x4a9a9d;
        (**(code **)(**(int **)(iVar2 + *(int *)(iVar2 + 0x54) * 4) + 0x34))();
      }
      if (*(int *)(iVar2 + 0x54) < 4) {
        *(undefined4 *)(*(int *)(iVar2 + 4 + *(int *)(iVar2 + 0x54) * 4) + 0x70) = 0xff;
        iStack_88 = 1;
        piStack_8c = (int *)0x4a9abc;
        (**(code **)(**(int **)(iVar2 + 4 + *(int *)(iVar2 + 0x54) * 4) + 0x34))();
      }
      if (DAT_0062f8bc == 0) {
        iStack_88 = 0x4a9aca;
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        iStack_88 = 0x4a9ae0;
        FUN_005c393c();
      }
      pcVar1 = (char *)(DAT_0062f8c0 + 0x44 + *(int *)(in_ECX + 0x334));
      *pcVar1 = *pcVar1 + '\x01';
      if (DAT_0062f8bc == 0) {
        iStack_88 = 0x4a9b03;
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        iStack_88 = 0x4a9b18;
        FUN_005c393c();
      }
      iStack_88 = (int)*(char *)(*(int *)(in_ECX + 0x334) + 0x44 + DAT_0062f8c0);
      piStack_8c = (int *)0x4a9b3c;
      FUN_004aa560();
      iStack_88 = 0x4a9b43;
      FUN_004a9630();
      *(undefined4 *)(in_ECX + 0x330) = 0;
    }
    *(int *)(in_ECX + 0x340) = *(int *)(in_ECX + 0x340) + 1;
  }
  iStack_88 = *(undefined4 *)(in_ECX + 0x228);
  piStack_8c = (int *)0x4a9cc5;
  FUN_0042c280();
  iStack_88 = 0x4a9cd1;
  (**(code **)**(undefined4 **)(in_ECX + 0x34c))();
  ExceptionList = local_14;
  return;
}


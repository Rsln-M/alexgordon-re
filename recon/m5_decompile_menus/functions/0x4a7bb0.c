// rea decompile_all
// name: FUN_004a7bb0
// address: 0x4a7bb0
// body: available
// range: 0x4a7bb0-0x4a875f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a7bb0(undefined4 param_1)

{
  int iVar1;
  int in_ECX;
  char *pcStack_210;
  char *pcStack_20c;
  undefined4 uStack_208;
  undefined1 auStack_1d4 [4];
  int local_1d0;
  int local_1cc;
  undefined1 *local_1c8;
  float local_1c4;
  float local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  void *local_1a8;
  undefined4 local_198;
  uint local_194;
  void *local_18c;
  undefined4 local_17c;
  uint local_178;
  void *local_170;
  uint local_15c;
  char local_120 [260];
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005e74cc;
  local_14 = ExceptionList;
  local_1c = DAT_006245e0 ^ (uint)auStack_1d4;
  ExceptionList = &local_14;
  local_1b4 = param_1;
  DAT_0062f210 = param_1;
  local_1c4 = 0.0;
  local_1c0 = 0.0;
  FUN_00409e80();
  FUN_004d2800();
  FUN_004af570();
  FUN_004d2810();
  iVar1 = *(int *)(in_ECX + 0x14d4);
  if (iVar1 == 0) goto LAB_004a8721;
  local_1c4 = (*(float *)(iVar1 + 0xc) - _DAT_0062f548 * *(float *)(*(int *)(iVar1 + 0x28) + 0x1c0))
              + _DAT_00628aac + _DAT_0062f550;
  local_1c0 = (*(float *)(iVar1 + 0x10) - *(float *)(*(int *)(iVar1 + 0x28) + 0x1c4) * _DAT_0062f54c
              ) + _DAT_00628ab0 + _DAT_0062f554;
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  iVar1 = *(int *)(in_ECX + 0x14d4);
  if (*(uint *)(DAT_0062f8c0 + 0x2c) < (uint)*(byte *)(iVar1 + 0x1c0)) {
LAB_004a8464:
    local_1c8 = auStack_1d4 + -0x2c;
    if (*(char *)(iVar1 + 0x1c8) == '\0') {
      uStack_208 = (char *)0x4a856c;
      FUN_00403890();
      FUN_0048b100();
      local_c = 2;
      local_1c8 = (undefined1 *)&uStack_208;
      pcStack_20c = "level";
      pcStack_210 = (char *)0x4a85bd;
      FUN_00403890();
      pcStack_20c = (char *)0x4a85c6;
      FUN_0048b100();
      local_c = CONCAT31(local_c._1_3_,3);
      local_1c8 = (undefined1 *)&pcStack_210;
      FUN_00403890("stage");
      FUN_0048b100();
      uStack_208 = (char *)0x4a8634;
      __snprintf(local_120,0x100,"%s %d %s %d \n^ff0000 %s");
      if (0xf < local_194) {
        _free(local_1a8);
      }
      local_194 = 0xf;
      local_198 = 0;
      local_1a8 = (void *)((uint)local_1a8 & 0xffffff00);
      if (0xf < local_178) {
        _free(local_18c);
      }
      local_17c = 0;
      local_c = 0xffffffff;
      local_178 = 0xf;
      local_18c = (void *)((uint)local_18c & 0xffffff00);
      if (0xf < local_15c) {
        _free(local_170);
      }
      FUN_00403890();
      local_c = 4;
    }
    else {
      uStack_208 = (char *)0x4a8484;
      local_1c8 = auStack_1d4 + -0x2c;
      FUN_00403890();
      FUN_0048b100();
      local_c = 0;
      local_1c8 = auStack_1d4 + -0x30;
      uStack_208 = "map_bonus_level";
      pcStack_20c = (char *)0x4a84bd;
      FUN_00403890();
      uStack_208 = (char *)0x4a84c6;
      FUN_0048b100();
      __snprintf(local_120,0x100,"%s\n^ff0000 %s");
      if (0xf < local_194) {
        _free(local_1a8);
      }
      local_198 = 0;
      local_c = 0xffffffff;
      local_194 = 0xf;
      local_1a8 = (void *)((uint)local_1a8 & 0xffffff00);
      if (0xf < local_178) {
        _free(local_18c);
      }
      FUN_00403890();
      local_c = 1;
    }
    local_1d0 = (int)ROUND(local_1c0);
    local_1cc = (int)ROUND(local_1c4);
    local_1c4 = (float)(local_1cc + -0x3c);
    local_1c0 = (float)(local_1d0 + -0x3c);
    local_1bc = 0x78;
    local_1b8 = 0x3c;
    FUN_004d43a0();
    local_c = 0xffffffff;
    if (0xf < local_194) {
      _free(local_1a8);
    }
  }
  else {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if ((uint)*(byte *)(*(int *)(in_ECX + 0x14d4) + 0x1c0) == *(uint *)(DAT_0062f8c0 + 0x2c)) {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar1 = *(int *)(in_ECX + 0x14d4);
      if (*(uint *)(DAT_0062f8c0 + 0x3c) < (uint)*(byte *)(iVar1 + 0x1c1)) goto LAB_004a8464;
    }
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    iVar1 = *(int *)(in_ECX + 0x14d4);
    if (*(char *)(DAT_0062f8c0 + 0x4c +
                 ((uint)*(byte *)(iVar1 + 0x1c1) + (uint)*(byte *)(iVar1 + 0x1c0) * 0x14) * 8) ==
        '\0') {
      if (*(char *)(iVar1 + 0x1c8) == '\0') {
        local_1c8 = auStack_1d4 + -0x2c;
        uStack_208 = (char *)0x4a82ee;
        FUN_00403890();
        FUN_0048b100();
        local_c = 0x11;
        local_1c8 = (undefined1 *)&uStack_208;
        pcStack_20c = "level";
        pcStack_210 = (char *)0x4a833c;
        FUN_00403890();
        pcStack_20c = (char *)0x4a8348;
        FUN_0048b100();
        local_c = CONCAT31(local_c._1_3_,0x12);
        local_1c8 = (undefined1 *)&pcStack_210;
        FUN_00403890("stage");
        FUN_0048b100();
        uStack_208 = (char *)0x4a83b9;
        __snprintf(local_120,0x100,"%s %d %s %d \n%s");
        FUN_004038d0();
        FUN_004038d0();
        local_c = 0xffffffff;
        FUN_004038d0();
        FUN_00403890();
        local_c = 0x13;
        local_1d0 = (int)ROUND(local_1c0);
        local_1cc = (int)ROUND(local_1c4);
        local_1c4 = (float)(local_1cc + -0x3c);
        local_1c0 = (float)(local_1d0 + -0x3c);
        local_1bc = 0x78;
        local_1b8 = 0x3c;
        FUN_004d43a0();
        local_c = 0xffffffff;
        FUN_004038d0();
        goto LAB_004a8721;
      }
      if (*(char *)(iVar1 + 0x1c2) == '\0') {
        local_1c8 = auStack_1d4 + -0x2c;
        uStack_208 = (char *)0x4a81ed;
        FUN_00403890();
        FUN_0048b100();
        local_c = 0xf;
        local_1c8 = auStack_1d4 + -0x30;
        uStack_208 = "map_bonus_level";
        pcStack_20c = (char *)0x4a822d;
        FUN_00403890();
        uStack_208 = (char *)0x4a8239;
        FUN_0048b100();
        __snprintf(local_120,0x100,"%s\n%s");
        FUN_004038d0();
        local_c = 0xffffffff;
        FUN_004038d0();
        FUN_00403890();
        local_c = 0x10;
        local_1d0 = (int)ROUND(local_1c0);
        local_1c0 = (float)(local_1d0 + -0x78);
        local_1b8 = 0x78;
      }
      else {
        iVar1 = FUN_0047e4f0();
        local_1c8 = auStack_1d4 + -0x2c;
        if (*(int *)(iVar1 + 0x38) < (int)(uint)*(byte *)(*(int *)(in_ECX + 0x14d4) + 0x1c2)) {
          uStack_208 = (char *)0x4a8085;
          FUN_00403890();
          FUN_0048b100();
          local_c = 0xb;
          local_1c8 = auStack_1d4 + -0x30;
          uStack_208 = "map_bonus_cost2";
          pcStack_20c = (char *)0x4a80c2;
          FUN_00403890();
          uStack_208 = (char *)0x4a80cb;
          FUN_0048b100();
          local_c._0_1_ = 0xc;
          local_1c8 = (undefined1 *)&pcStack_20c;
          pcStack_210 = "map_bonus_cost1";
          FUN_00403890();
          pcStack_210 = (char *)0x4a8111;
          FUN_0048b100();
          local_c = CONCAT31(local_c._1_3_,0xd);
          local_1c8 = (undefined1 *)&pcStack_210;
          FUN_00403890("map_bonus_level");
          FUN_0048b100();
          uStack_208 = (char *)0x4a8171;
          __snprintf(local_120,0x100,"%s\n%s %d %s\n^ff0000 %s");
          FUN_004038d0();
          FUN_004038d0();
          FUN_004038d0();
          local_c = 0xffffffff;
          FUN_004038d0();
          FUN_00403890();
          local_c = 0xe;
        }
        else {
          uStack_208 = (char *)0x4a7f0b;
          local_1c8 = auStack_1d4 + -0x2c;
          FUN_00403890();
          FUN_0048b100();
          local_c = 7;
          local_1c8 = auStack_1d4 + -0x30;
          uStack_208 = "map_bonus_cost2";
          pcStack_20c = (char *)0x4a7f4b;
          FUN_00403890();
          uStack_208 = (char *)0x4a7f54;
          FUN_0048b100();
          local_c._0_1_ = 8;
          local_1c8 = (undefined1 *)&pcStack_20c;
          pcStack_210 = "map_bonus_cost1";
          FUN_00403890();
          pcStack_210 = (char *)0x4a7f97;
          FUN_0048b100();
          local_c = CONCAT31(local_c._1_3_,9);
          local_1c8 = (undefined1 *)&pcStack_210;
          FUN_00403890("map_bonus_level");
          FUN_0048b100();
          uStack_208 = (char *)0x4a7ff7;
          __snprintf(local_120,0x100,"%s\n%s %d %s\n%s");
          FUN_004038d0();
          FUN_004038d0();
          FUN_004038d0();
          local_c = 0xffffffff;
          FUN_004038d0();
          FUN_00403890();
          local_c = 10;
        }
        local_1d0 = (int)ROUND(local_1c0);
        local_1c0 = (float)(local_1d0 + -0x78);
        local_1b8 = 0x78;
      }
    }
    else {
      local_1c8 = auStack_1d4 + -0x2c;
      uStack_208 = (char *)0x4a7db4;
      FUN_00403890();
      FUN_0048b100();
      local_c = 5;
      local_1c8 = auStack_1d4 + -0x30;
      uStack_208 = "map_bonus_level";
      pcStack_20c = (char *)0x4a7df1;
      FUN_00403890();
      uStack_208 = (char *)0x4a7dfd;
      FUN_0048b100();
      __snprintf(local_120,0x100,"%s\n%s");
      FUN_004038d0();
      local_c = 0xffffffff;
      FUN_004038d0();
      FUN_00403890();
      local_c = 6;
      local_1d0 = (int)ROUND(local_1c0);
      local_1c0 = (float)(local_1d0 + -0x3c);
      local_1b8 = 0x3c;
    }
    local_1cc = (int)ROUND(local_1c4);
    local_1c4 = (float)(local_1cc + -0x3c);
    local_1bc = 0x78;
    FUN_004d43a0();
    local_c = 0xffffffff;
    FUN_004038d0();
  }
LAB_004a8721:
  FUN_0049f590();
  FUN_0042c5d0();
  ExceptionList = local_14;
  __security_check_cookie(local_1c ^ (uint)auStack_1d4);
  return;
}


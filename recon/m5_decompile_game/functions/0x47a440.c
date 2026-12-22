// rea decompile_all
// name: FUN_0047a440
// address: 0x47a440
// body: available
// range: 0x47a440-0x47a978 inclusive
// range: 0x47a980-0x47abfc inclusive
// range: 0x47ac00-0x47ada0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047a440(undefined4 param_1)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int in_ECX;
  int *extraout_EDX;
  int *piVar6;
  int extraout_EDX_00;
  int iVar7;
  float10 fVar8;
  undefined1 auStack_134 [2];
  undefined1 auStack_132 [22];
  int local_11c;
  float local_118;
  float local_114;
  int local_110;
  int local_10c;
  undefined4 local_108;
  int local_104;
  int *local_100;
  undefined4 local_fc;
  void *local_f8;
  int local_f4;
  undefined4 local_f0;
  undefined4 local_e8;
  uint local_e4;
  undefined1 local_e0 [4];
  void *local_dc;
  undefined4 local_cc;
  uint local_c8;
  char local_c4 [32];
  char local_a4 [32];
  uint local_84;
  void *local_4c;
  undefined1 *puStack_48;
  undefined4 local_44;
  
  local_44 = 0xffffffff;
  puStack_48 = &LAB_005e980c;
  local_4c = ExceptionList;
  local_84 = DAT_006245e0 ^ (uint)auStack_134;
  uVar2 = DAT_006245e0 ^ (uint)(auStack_134 + -0xc);
  ExceptionList = &local_4c;
  if (((DAT_00628b04 != 0) || (*(int *)(DAT_0062f234 + 0x674) == 0)) ||
     (*(int *)(*(int *)(DAT_0062f234 + 0x638) + 0x88) != 1)) {
    FUN_004af550();
    FUN_004d2810(uVar2);
    FUN_004d28a0(0,0,*(undefined4 *)(in_ECX + 0x38),*(undefined4 *)(in_ECX + 0x3c));
    DAT_0062f210 = param_1;
    local_114 = 0.0;
    local_110 = 0;
    FUN_00409e80();
    FUN_004d2860();
    FUN_004d2840();
    FUN_004af570(0xff,0xff);
    FUN_004d2810();
    FUN_004d2c50(*(undefined4 *)(in_ECX + 0x1584),*(undefined4 *)(in_ECX + 0x1588));
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    __snprintf(local_c4,0x20,"%07d");
    FUN_004d2800();
    pcVar3 = local_c4;
    local_e4 = 0xf;
    local_e8 = 0;
    local_f8 = (void *)((uint)local_f8 & 0xffffff00);
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    FUN_00403ad0(local_c4,(int)pcVar3 - (int)(local_c4 + 1));
    local_44 = 0;
    FUN_004d3fa0(&local_fc,*(undefined4 *)(in_ECX + 0x1590),*(undefined4 *)(in_ECX + 0x1594),
                 0xffffffff,0xffffffff,1,0,0xffffffff,0xffffffff);
    local_44 = 0xffffffff;
    if (0xf < local_e4) {
      _free(local_f8);
    }
    FUN_004af570(0xff,0xff);
    FUN_004d2810();
    FUN_004d2c50(*(undefined4 *)(in_ECX + 0x159c),*(undefined4 *)(in_ECX + 0x15a0));
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    __snprintf(local_c4,0x20,"%d-%d",*(int *)(DAT_0062f8c0 + 0x28) + 1);
    FUN_004d2800();
    pcVar3 = local_c4;
    local_e4 = 0xf;
    local_e8 = 0;
    local_f8 = (void *)((uint)local_f8 & 0xffffff00);
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    FUN_00403ad0(local_c4,(int)pcVar3 - (int)(local_c4 + 1));
    local_44 = 1;
    FUN_004d3fa0(&local_fc,*(undefined4 *)(in_ECX + 0x15a8),*(undefined4 *)(in_ECX + 0x15ac),
                 0xffffffff,1,1,0,0xffffffff,0xffffffff);
    local_44 = 0xffffffff;
    if (0xf < local_e4) {
      _free(local_f8);
    }
    FUN_004d2c50(*(undefined4 *)(in_ECX + 0x156c),*(undefined4 *)(in_ECX + 0x1570));
    __snprintf(local_c4,0x20,"x %d");
    FUN_004d2800();
    pcVar3 = local_c4;
    local_e4 = 0xf;
    local_e8 = 0;
    local_f8 = (void *)((uint)local_f8 & 0xffffff00);
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    FUN_00403ad0(local_c4,(int)pcVar3 - (int)(local_c4 + 1));
    local_44 = 2;
    FUN_004d3fa0(&local_fc,*(undefined4 *)(in_ECX + 0x1578),*(undefined4 *)(in_ECX + 0x157c),
                 0xffffffff,0xffffffff,1,0,0xffffffff,0xffffffff);
    local_44 = 0xffffffff;
    if (0xf < local_e4) {
      _free(local_f8);
    }
    if (0 < *(int *)(in_ECX + 0x1624)) {
      FUN_004d2860();
      FUN_004af570(0xff,(*(int *)(in_ECX + 0x1624) * 0xff) / 0x14);
      FUN_004d2810();
      FUN_004d2c50(*(undefined4 *)(in_ECX + 0x15c4),*(undefined4 *)(in_ECX + 0x15c8));
      local_118 = *(float *)(in_ECX + 0x114);
      if (0.001 < local_118) {
        local_100 = *(int **)(in_ECX + 0x118);
        local_118 = ((float)*(int *)(*(int *)(in_ECX + 0x15d8) + 0x24) * *(float *)(in_ECX + 0x114))
                    / (float)local_100;
        local_11c = (int)ROUND(local_118);
        local_108 = *(undefined4 *)(*(int *)(in_ECX + 0x15d8) + 0x28);
        local_114 = 0.0;
        local_110 = 0;
        local_10c = local_11c;
        FUN_004d2d70(*(int *)(in_ECX + 0x15d8),*(undefined4 *)(in_ECX + 0x15d0),
                     *(undefined4 *)(in_ECX + 0x15d4));
      }
      FUN_004af570(0xff,0xff);
      FUN_004d2810();
      FUN_004d2860();
    }
    local_110 = *(int *)(in_ECX + 0x17b0);
    local_114 = *(float *)(in_ECX + 0x17ac);
    uVar2 = 0;
    if (*(int *)(in_ECX + 0x1638) != 0) {
      do {
        FUN_0047ddc0();
        local_110 = local_110 + *(int *)(in_ECX + 0x17b4);
        uVar2 = uVar2 + 1;
      } while (uVar2 < *(uint *)(in_ECX + 0x1638));
    }
    local_118 = *(float *)(in_ECX + 0x10c);
    fVar8 = (float10)FUN_005dec60((double)local_118);
    local_118 = (float)fVar8;
    local_11c = (int)ROUND(local_118);
    local_110 = *(undefined4 *)(in_ECX + 0x15b8);
    local_114 = *(float *)(in_ECX + 0x15b4);
    if (0 < local_11c) {
      local_104 = local_11c;
      do {
        FUN_004d2c50(local_114,local_110);
        local_114 = (float)((int)local_114 +
                           *(int *)(*(int *)(in_ECX + 0x15c0) + 0x24) + *(int *)(in_ECX + 0x15bc));
        local_104 = local_104 + -1;
      } while (local_104 != 0);
    }
    local_118 = (*(float *)(in_ECX + 0x10c) - (float)local_11c) *
                (float)*(int *)(*(int *)(in_ECX + 0x15c0) + 0x24);
    local_11c = (int)ROUND(local_118);
    if (0 < local_11c) {
      local_f0 = *(undefined4 *)(*(int *)(in_ECX + 0x15c0) + 0x28);
      local_fc = 0;
      local_f8 = (void *)0x0;
      local_f4 = local_11c;
      FUN_004d2d70(*(int *)(in_ECX + 0x15c0),local_114,local_110);
    }
    if (*(char *)(in_ECX + 0x14b9) == '\0') {
      FUN_004d2c50(*(undefined4 *)(in_ECX + 0x1554),*(undefined4 *)(in_ECX + 0x1558));
      __snprintf(local_a4,0x20,"%d");
      FUN_004d2800();
      pcVar3 = local_a4;
      local_c8 = 0xf;
      local_cc = 0;
      local_dc = (void *)((uint)local_dc & 0xffffff00);
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      FUN_00403ad0(local_a4,(int)pcVar3 - (int)(local_a4 + 1));
      local_44 = 3;
      FUN_004d3fa0(local_e0,*(undefined4 *)(in_ECX + 0x1560),*(undefined4 *)(in_ECX + 0x1564),0,1,1,
                   0,0xffffffff,0xffffffff);
      local_44 = 0xffffffff;
      if (0xf < local_c8) {
        _free(local_dc);
      }
      local_c8 = 0xf;
      local_cc = 0;
      local_dc = (void *)((uint)local_dc & 0xffffff00);
    }
    else {
      iVar7 = *(int *)(in_ECX + 0xa8);
      if ((uint)*(ushort *)(iVar7 + 0x17a) * 1000 == 0) {
        if ((*(char *)(iVar7 + 0x179) != '\0') || (*(char *)(iVar7 + 0x17d) != '\0')) {
          uVar4 = FUN_005de530();
          uVar5 = FUN_005de530();
          FUN_004d2c50(uVar5,uVar4);
          FUN_0047aef0();
        }
      }
      else if ((*(char *)(iVar7 + 0x179) == '\0') && (*(char *)(iVar7 + 0x17d) == '\0')) {
        uVar4 = FUN_005de530();
        uVar5 = FUN_005de530();
        FUN_004d2c50(uVar5,uVar4);
        FUN_0047adb0(param_1,in_ECX + 0x1518);
      }
      else {
        FUN_004d2c50(*(undefined4 *)(in_ECX + 0x1534),*(undefined4 *)(in_ECX + 0x1538));
        FUN_004d2c50(*(undefined4 *)(in_ECX + 0x153c),*(undefined4 *)(in_ECX + 0x1540));
        FUN_0047adb0(param_1,in_ECX + 0x1520);
        FUN_0047aef0();
      }
    }
    FUN_004889d0();
    local_100 = (int *)(in_ECX + 0x14e4);
    local_118 = 4.2039e-45;
    do {
      FUN_004d2860();
      local_104 = 0;
      if (0 < *extraout_EDX) {
        local_11c = 0;
        piVar6 = extraout_EDX;
        do {
          iVar7 = piVar6[1] + local_11c;
          if ((*(int *)(iVar7 + 0xf4) != 0) && (*(int *)(iVar7 + 0xf4) != 4)) {
            fVar8 = (float10)FUN_004d2810();
            local_114 = (float)(fVar8 * (float10)*(int *)(iVar7 + 0x88) +
                               (float10)*(float *)(iVar7 + 0x78));
            FUN_004d3730(iVar7 + 0x80,local_114,
                         (float)((float10)*(int *)(iVar7 + 0x8c) * fVar8 +
                                (float10)*(float *)(iVar7 + 0x7c)));
            piVar6 = local_100;
          }
          local_11c = local_11c + 0xf8;
          local_104 = local_104 + 1;
        } while (local_104 < *piVar6);
      }
      FUN_004d2860();
      local_100 = (int *)(extraout_EDX_00 + 0x10);
      local_118 = (float)((int)local_118 + -1);
    } while (local_118 != 0.0);
    FUN_004871a0();
    FUN_0049f590();
    FUN_0042c5d0(*(undefined4 *)(in_ECX + 0x17e0),param_1);
  }
  ExceptionList = local_4c;
  __security_check_cookie(local_84 ^ (uint)auStack_134);
  return;
}


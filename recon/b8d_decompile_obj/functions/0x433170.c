// rea decompile_all
// name: FUN_00433170
// address: 0x433170
// body: available
// range: 0x433170-0x434ba1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00433170(void)

{
  undefined4 *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  byte bVar6;
  ushort uVar7;
  int iVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  int in_ECX;
  uint uVar15;
  float *pfVar16;
  float10 fVar17;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 extraout_ST0_01;
  float10 extraout_ST0_02;
  float10 extraout_ST0_03;
  float10 extraout_ST0_04;
  float10 extraout_ST0_05;
  float10 extraout_ST0_06;
  float10 fVar18;
  float10 extraout_ST0_07;
  float10 extraout_ST1;
  float10 extraout_ST1_00;
  float10 extraout_ST1_01;
  float10 extraout_ST1_02;
  float10 extraout_ST1_03;
  float10 extraout_ST1_04;
  float10 extraout_ST1_05;
  float10 extraout_ST1_06;
  float fVar19;
  float fVar20;
  float fVar21;
  int local_f4;
  int local_e8;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_bc [8];
  uint local_9c;
  undefined8 local_98;
  float local_90;
  float local_8c;
  int local_88;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float *local_60;
  int local_5c;
  int local_58;
  uint *local_54;
  uint local_50;
  undefined4 *local_4c;
  uint *local_48;
  float *local_44;
  undefined4 *local_40;
  uint *local_3c;
  float local_38;
  uint local_34;
  undefined4 local_30;
  float local_24;
  float local_20;
  float local_18;
  
  local_98 = *(double *)(in_ECX + 0x1c4);
  if (*(short *)(in_ECX + 0x1cc) != 0) {
    fVar2 = (float)*(int *)(in_ECX + 0x1fc);
    if (*(int *)(in_ECX + 0x1fc) < 0) {
      fVar2 = fVar2 + 4.2949673e+09;
    }
    local_98._4_4_ = (float)((ulonglong)local_98 >> 0x20);
    local_98 = (double)CONCAT44(local_98._4_4_,
                                (float)(&DAT_0062c988)
                                       [(int)ROUND(((fVar2 * 3.1415927) /
                                                   (float)(int)*(short *)(in_ECX + 0x1cc)) *
                                                   162.9748) & 0x3ff] * *(float *)(in_ECX + 0x1d0) +
                                (float)local_98);
  }
  if (*(short *)(in_ECX + 0x1ce) != 0) {
    fVar2 = (float)*(int *)(in_ECX + 0x1fc);
    if (*(int *)(in_ECX + 0x1fc) < 0) {
      fVar2 = fVar2 + 4.2949673e+09;
    }
    local_98 = (double)CONCAT44((float)(&DAT_0062c988)
                                       [(int)ROUND(((fVar2 * 3.1415927) /
                                                   (float)(int)*(short *)(in_ECX + 0x1ce)) *
                                                   162.9748) & 0x3ff] * *(float *)(in_ECX + 0x1d4) +
                                local_98._4_4_,(float)local_98);
  }
  bVar6 = *(byte *)(in_ECX + 0x1c0);
  local_bc[6] = 0.0;
  local_bc[4] = 0.0;
  local_bc[2] = 0.0;
  local_bc[0] = 0.0;
  local_bc[7] = 0.0;
  local_bc[5] = 0.0;
  local_bc[3] = 0.0;
  local_bc[1] = 0.0;
  fVar2 = (float)local_98;
  if ((bVar6 == 0) || (bVar6 == 2)) {
    local_f4 = *(int *)(in_ECX + 0x2c);
    local_50 = (uint)*(ushort *)(local_f4 + 6);
    uVar15 = (uint)bVar6;
    if ((*(ushort *)(local_f4 + 6) & 0x100) != 0) {
      uVar12 = uVar15 - 2 & 3;
      local_bc[uVar12 * 2] = (float)local_98 + local_bc[uVar12 * 2];
      fVar3 = local_98._4_4_;
      local_bc[uVar12 * 2 + 1] = local_98._4_4_ + local_bc[uVar12 * 2 + 1];
      uVar15 = uVar15 - 1;
      goto LAB_00433360;
    }
    pfVar16 = local_bc + (uVar15 & 3) * 2;
  }
  else {
    local_f4 = *(int *)(in_ECX + 0x2c);
    local_50 = (uint)*(ushort *)(local_f4 + 6);
    uVar15 = (uint)bVar6;
    if ((char)*(ushort *)(local_f4 + 6) < '\0') {
      uVar12 = uVar15 - 2 & 3;
      local_bc[uVar12 * 2] = (float)local_98 + local_bc[uVar12 * 2];
      fVar3 = local_98._4_4_;
      local_bc[uVar12 * 2 + 1] = local_98._4_4_ + local_bc[uVar12 * 2 + 1];
      uVar15 = uVar15 - 1;
      goto LAB_00433360;
    }
    pfVar16 = local_bc + (uVar15 & 3) * 2;
  }
  *pfVar16 = (float)local_98 + *pfVar16;
  fVar3 = local_98._4_4_;
  pfVar16[1] = local_98._4_4_ + pfVar16[1];
  uVar15 = bVar6 + 1;
LAB_00433360:
  iVar8 = *(int *)(local_f4 + 8);
  uVar15 = uVar15 & 3;
  pfVar16 = (float *)(*(int *)(in_ECX + 0x28) + 0x1c0);
  local_60 = pfVar16;
  local_bc[uVar15 * 2] = local_bc[uVar15 * 2] + fVar2;
  local_bc[uVar15 * 2 + 1] = fVar3 + local_bc[uVar15 * 2 + 1];
  local_9c = (uint)*(byte *)(local_f4 + 0x13a);
  if (iVar8 == 0) {
    return;
  }
  puVar1 = (undefined4 *)(in_ECX + 0x32);
  if ((local_50 & 0x200) == 0) {
    if (*(float *)(in_ECX + 0x24) == 0.0) {
      local_c8 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      local_e0 = local_bc[0] + local_c8;
      fVar2 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_dc = local_bc[1] + fVar2;
      local_d0 = *(float *)(in_ECX + 0x1c) + local_c8;
      local_d8 = local_bc[2] + local_d0;
      local_d4 = local_bc[3] + fVar2;
      local_d0 = local_d0 + local_bc[4];
      fVar2 = fVar2 + *(float *)(in_ECX + 0x20);
      local_cc = local_bc[5] + fVar2;
      local_c8 = local_bc[6] + local_c8;
      fVar2 = fVar2 + local_bc[7];
    }
    else {
      fVar2 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
      fVar17 = (float10)FUN_00401740(fVar2);
      local_98 = (double)CONCAT44(local_98._4_4_,(float)fVar17);
      fVar17 = (float10)FUN_00401760(fVar2);
      fVar2 = (float)fVar17;
      local_24 = *(float *)(in_ECX + 0xc);
      local_20 = -fVar2;
      local_18 = *(float *)(in_ECX + 0x10);
      local_bc[0] = *(float *)(in_ECX + 0x14) + local_bc[0];
      local_bc[1] = *(float *)(in_ECX + 0x18) + local_bc[1];
      local_e0 = local_24 + local_bc[1] * fVar2 + local_bc[0] * (float)local_98;
      local_dc = local_18 + local_20 * local_bc[0] + (float)local_98 * local_bc[1];
      fVar3 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      local_bc[2] = fVar3 + local_bc[2];
      local_bc[3] = *(float *)(in_ECX + 0x18) + local_bc[3];
      local_d8 = local_bc[3] * fVar2 + (float)local_98 * local_bc[2] + local_24;
      local_d4 = local_bc[3] * (float)local_98 + local_20 * local_bc[2] + local_18;
      local_bc[4] = local_bc[4] + fVar3;
      fVar3 = *(float *)(in_ECX + 0x20) + *(float *)(in_ECX + 0x18);
      local_d0 = (fVar3 + local_bc[5]) * fVar2 + local_bc[4] * (float)local_98 + local_24;
      local_cc = (fVar3 + local_bc[5]) * (float)local_98 + local_20 * local_bc[4] + local_18;
      local_bc[6] = *(float *)(in_ECX + 0x14) + local_bc[6];
      local_c8 = local_bc[6] * (float)local_98 + (local_bc[7] + fVar3) * fVar2 + local_24;
      fVar2 = local_20 * local_bc[6] + (local_bc[7] + fVar3) * (float)local_98 + local_18;
      pfVar16 = local_60;
      local_98 = (double)fVar3;
    }
    uVar7 = *(ushort *)(local_f4 + 6);
    fVar3 = _DAT_0062f548 * *pfVar16;
    local_bc[0] = _DAT_0062f550 + _DAT_00628aac + (local_e0 - fVar3);
    fVar21 = pfVar16[1] * _DAT_0062f54c;
    local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (local_dc - fVar21);
    local_bc[2] = (local_d8 - fVar3) + _DAT_00628aac + _DAT_0062f550;
    local_bc[3] = (local_d4 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
    local_bc[4] = (local_d0 - fVar3) + _DAT_00628aac + _DAT_0062f550;
    local_bc[5] = (local_cc - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
    local_bc[6] = (local_c8 - fVar3) + _DAT_00628aac + _DAT_0062f550;
    local_bc[7] = _DAT_0062f554 + (fVar2 - fVar21) + _DAT_00628ab0;
    FUN_004019d0(iVar8,uVar7 & 0x80,uVar7 & 0x100,uVar7 & 0x10,local_9c);
    return;
  }
  fVar2 = *(float *)(in_ECX + 0xc);
  fVar3 = *(float *)(in_ECX + 0x14);
  local_e8 = FUN_004d4db0();
  fVar21 = *(float *)(in_ECX + 0x10);
  fVar20 = *(float *)(in_ECX + 0x18);
  local_e8 = (int)ROUND(fVar2 + fVar3) % local_e8;
  iVar13 = FUN_004d4da0();
  local_88 = (int)ROUND(fVar21 + fVar20) % iVar13;
  if (local_e8 < 0) {
    iVar14 = FUN_004d4db0();
    local_e8 = local_e8 + iVar14;
  }
  if (local_88 < 0) {
    local_88 = local_88 + iVar13;
  }
  fVar3 = *(float *)(in_ECX + 0x20);
  local_5c = local_e8 + (int)ROUND(*(float *)(in_ECX + 0x1c));
  fVar2 = (float)(int)ROUND(fVar3);
  local_58 = local_88 + (int)fVar2;
  iVar13 = FUN_004d4da0();
  if (iVar13 < local_58) {
    iVar14 = FUN_004d4db0();
    local_54 = (uint *)(in_ECX + 0x4e);
    if (iVar14 < local_5c) {
      fVar9 = (float)local_e8;
      fVar21 = ((float)iVar14 - fVar9) / *(float *)(in_ECX + 0x1c);
      local_74 = (float)local_88;
      fVar20 = ((float)iVar13 - local_74) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar20);
      local_44 = (float *)(in_ECX + 0x46);
      FUN_00406030(fVar21);
      local_40 = (undefined4 *)(in_ECX + 0x4a);
      FUN_00406030(fVar20);
      FUN_00406030(fVar21);
      FUN_00406030(fVar20);
      local_48 = (uint *)(in_ECX + 0x3e);
      FUN_00406030(fVar20);
      local_3c = (uint *)(in_ECX + 0x36);
      FUN_00406030(fVar21);
      local_4c = (undefined4 *)(in_ECX + 0x3a);
      FUN_00406030(fVar20);
      FUN_00406030(fVar21);
      FUN_00406030(fVar20);
      fVar17 = (float10)*(float *)(in_ECX + 0xc) + (float10)*(float *)(in_ECX + 0x14);
      local_84 = *(float *)(in_ECX + 0x42);
      local_70 = (float)*puVar1;
      fVar21 = (float)fVar17;
      fVar20 = *(float *)(in_ECX + 0x10);
      fVar19 = *(float *)(in_ECX + 0x18);
      iVar13 = FUN_004d4db0();
      fVar11 = local_90;
      local_80 = local_90;
      local_6c = (float)local_30;
      fVar4 = (float)(((float10)iVar13 + fVar17) - (float10)local_e8);
      local_90 = (float)FUN_004d4da0();
      local_78 = local_8c;
      local_7c = local_38;
      local_64 = (float)local_9c;
      fVar5 = (float)(((float10)(int)local_90 + extraout_ST1) - (float10)local_74);
      fVar10 = _DAT_0062f548 * *local_60;
      local_bc[0] = _DAT_0062f550 + _DAT_00628aac + (fVar21 - fVar10);
      fVar21 = local_60[1] * _DAT_0062f54c;
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + ((fVar20 + fVar19) - fVar21);
      local_bc[2] = (fVar4 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = ((float)extraout_ST0 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar4 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[5] = (fVar5 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = ((float)extraout_ST0_00 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[7] = _DAT_0062f554 + (fVar5 - fVar21) + _DAT_00628ab0;
      local_68 = fVar2;
      FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,fVar9,local_88,(float)iVar13,
                   (float)(int)local_90);
      iVar13 = FUN_004d4db0();
      fVar20 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      fVar4 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      fVar19 = *(float *)(in_ECX + 0x1c) + fVar20;
      local_80 = *local_44;
      local_70 = (float)local_30;
      local_6c = (float)*local_3c;
      local_84 = fVar11;
      iVar14 = FUN_004d4da0();
      pfVar16 = local_60;
      local_7c = (float)local_98;
      local_78 = local_38;
      fVar21 = (float)(((float10)iVar14 + extraout_ST1_00) - (float10)local_74);
      fVar5 = _DAT_0062f548 * *local_60;
      local_bc[0] = _DAT_0062f550 + _DAT_00628aac + ((((float)iVar13 + fVar20) - fVar9) - fVar5);
      fVar20 = local_60[1] * _DAT_0062f54c;
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar4 - fVar20);
      local_bc[2] = (fVar19 - fVar5) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = (fVar4 - fVar20) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar19 - fVar5) + _DAT_00628aac + _DAT_0062f550;
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      local_90 = (float)(local_5c - iVar13);
      local_bc[5] = (fVar21 - fVar20) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = ((float)extraout_ST0_01 - fVar5) + _DAT_00628aac + _DAT_0062f550;
      local_bc[7] = _DAT_0062f554 + (fVar21 - fVar20) + _DAT_00628ab0;
      local_68 = fVar3;
      local_64 = fVar2;
      FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,0,local_88,(float)(int)local_90,(float)iVar14);
      fVar21 = *(float *)(in_ECX + 0xc);
      fVar20 = *(float *)(in_ECX + 0x14);
      iVar13 = FUN_004d4da0();
      local_70 = (float)local_9c;
      local_84 = local_8c;
      fVar5 = ((float)iVar13 + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18)) - local_74;
      fVar17 = extraout_ST0_02;
      fVar18 = extraout_ST1_01;
      iVar14 = FUN_004d4db0();
      fVar19 = (float)(((float10)iVar14 + fVar18) - (float10)local_e8);
      local_80 = local_38;
      local_68 = (float)local_50;
      local_7c = (float)local_34;
      fVar4 = (float)((float10)*(float *)(in_ECX + 0x20) + extraout_ST1_02);
      local_78 = (float)*local_54;
      local_64 = (float)*local_48;
      fVar10 = _DAT_0062f548 * *pfVar16;
      local_bc[0] = _DAT_0062f550 + _DAT_00628aac + ((fVar21 + fVar20) - fVar10);
      fVar21 = pfVar16[1] * _DAT_0062f54c;
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar5 - fVar21);
      local_bc[2] = (fVar19 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = ((float)extraout_ST0_03 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar19 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[5] = (fVar4 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = ((float)fVar17 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      local_9c = local_58 - iVar13;
      local_bc[7] = _DAT_0062f554 + (fVar4 - fVar21) + _DAT_00628ab0;
      local_6c = fVar2;
      FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,fVar9,0,(float)iVar14,(float)(int)local_9c);
      iVar13 = FUN_004d4db0();
      fVar21 = *(float *)(in_ECX + 0xc);
      fVar20 = *(float *)(in_ECX + 0x14);
      iVar14 = FUN_004d4da0();
      fVar4 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_84 = local_38;
      local_80 = (float)local_98;
      fVar5 = ((float)iVar14 + fVar4) - local_74;
      local_7c = (float)*local_40;
      fVar19 = (float)((float10)*(float *)(in_ECX + 0x1c) + extraout_ST1_03);
      fVar4 = *(float *)(in_ECX + 0x20) + fVar4;
      local_68 = (float)*local_4c;
      fVar10 = _DAT_0062f548 * *pfVar16;
      local_64 = (float)local_50;
      local_78 = (float)local_34;
      local_bc[0] = _DAT_0062f550 +
                    _DAT_00628aac + ((((float)iVar13 + fVar21 + fVar20) - fVar9) - fVar10);
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar21 = pfVar16[1] * _DAT_0062f54c;
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar5 - fVar21);
      local_bc[2] = (fVar19 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = (fVar5 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar19 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[5] = (fVar4 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = ((float)extraout_ST0_04 - fVar10) + _DAT_00628aac + _DAT_0062f550;
      local_bc[7] = _DAT_0062f554 + (fVar4 - fVar21) + _DAT_00628ab0;
      fVar21 = (float)(local_58 - iVar14);
      fVar20 = (float)(local_5c - iVar13);
      iVar13 = 0;
      fVar19 = 0.0;
      local_70 = fVar2;
      local_6c = fVar3;
    }
    else {
      local_74 = (float)local_88;
      fVar2 = ((float)iVar13 - local_74) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar2);
      local_44 = (float *)(in_ECX + 0x46);
      local_40 = (undefined4 *)(in_ECX + 0x4a);
      FUN_00406030(fVar2);
      local_48 = (uint *)(in_ECX + 0x3e);
      FUN_00406030(fVar2);
      local_3c = (uint *)(in_ECX + 0x36);
      local_4c = (undefined4 *)(in_ECX + 0x3a);
      FUN_00406030(fVar2);
      fVar21 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      local_70 = *(float *)(in_ECX + 0x42);
      local_84 = (float)*puVar1;
      local_6c = *local_44;
      fVar19 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_80 = (float)*local_3c;
      fVar20 = *(float *)(in_ECX + 0x1c) + fVar21;
      iVar13 = FUN_004d4da0();
      fVar9 = local_90;
      local_68 = local_90;
      fVar2 = (float)(((float10)iVar13 + extraout_ST1_04) - (float10)local_74);
      local_78 = (float)local_98;
      fVar4 = _DAT_0062f548 * *local_60;
      local_7c = (float)local_9c;
      local_bc[0] = _DAT_0062f550 + _DAT_00628aac + (fVar21 - fVar4);
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar21 = local_60[1] * _DAT_0062f54c;
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar19 - fVar21);
      local_bc[2] = (fVar20 - fVar4) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = (fVar19 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar20 - fVar4) + _DAT_00628aac + _DAT_0062f550;
      local_bc[5] = (fVar2 - fVar21) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = ((float)extraout_ST0_05 - fVar4) + _DAT_00628aac + _DAT_0062f550;
      local_bc[7] = _DAT_0062f554 + (fVar2 - fVar21) + _DAT_00628ab0;
      local_8c = (float)local_5c;
      fVar19 = (float)local_e8;
      local_64 = fVar3;
      FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,fVar19,local_88,local_8c,(float)iVar13);
      fVar2 = *(float *)(in_ECX + 0xc);
      fVar21 = *(float *)(in_ECX + 0x14);
      iVar14 = FUN_004d4da0();
      fVar4 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_84 = (float)local_98;
      local_80 = (float)local_9c;
      fVar5 = ((float)iVar14 + fVar4) - local_74;
      local_68 = (float)*local_40;
      local_7c = (float)*local_4c;
      local_64 = (float)*local_54;
      local_78 = (float)*local_48;
      fVar20 = (float)((float10)*(float *)(in_ECX + 0x1c) + extraout_ST1_05);
      local_6c = fVar9;
      fVar4 = *(float *)(in_ECX + 0x20) + fVar4;
      fVar9 = _DAT_0062f548 * *local_60;
      local_bc[0] = _DAT_0062f550 + _DAT_00628aac + ((fVar2 + fVar21) - fVar9);
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar2 = local_60[1] * _DAT_0062f54c;
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar5 - fVar2);
      local_bc[2] = (fVar20 - fVar9) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = (fVar5 - fVar2) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar20 - fVar9) + _DAT_00628aac + _DAT_0062f550;
      local_bc[5] = (fVar4 - fVar2) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = ((float)extraout_ST0_06 - fVar9) + _DAT_00628aac + _DAT_0062f550;
      local_bc[7] = _DAT_0062f554 + (fVar4 - fVar2) + _DAT_00628ab0;
      iVar13 = 0;
      fVar20 = local_8c;
      fVar21 = (float)(local_58 - iVar14);
      local_70 = fVar3;
    }
  }
  else {
    iVar13 = FUN_004d4db0();
    if (local_5c <= iVar13) {
      fVar2 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      fVar21 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      fVar3 = *(float *)(in_ECX + 0x1c) + fVar2;
      fVar20 = *(float *)(in_ECX + 0x20) + fVar21;
      fVar19 = _DAT_0062f548 * *local_60;
      local_bc[0] = _DAT_0062f550 + _DAT_00628aac + (fVar2 - fVar19);
      fVar4 = local_60[1] * _DAT_0062f54c;
      local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar21 - fVar4);
      local_bc[2] = (fVar3 - fVar19) + _DAT_00628aac + _DAT_0062f550;
      local_bc[3] = (fVar21 - fVar4) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[4] = (fVar3 - fVar19) + _DAT_00628aac + _DAT_0062f550;
      local_bc[5] = (fVar20 - fVar4) + _DAT_00628ab0 + _DAT_0062f554;
      local_bc[6] = (fVar2 - fVar19) + _DAT_00628aac + _DAT_0062f550;
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      local_bc[7] = _DAT_0062f554 + (fVar20 - fVar4) + _DAT_00628ab0;
      FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,(float)local_e8,local_88,(float)local_5c,
                   (float)local_58);
      return;
    }
    fVar5 = (float)local_e8;
    local_44 = (float *)(in_ECX + 0x46);
    fVar2 = ((float)iVar13 - fVar5) / *(float *)(in_ECX + 0x1c);
    FUN_00406030(fVar2);
    local_54 = (uint *)(in_ECX + 0x4e);
    local_40 = (undefined4 *)(in_ECX + 0x4a);
    FUN_00406030(fVar2);
    local_3c = (uint *)(in_ECX + 0x36);
    FUN_00406030(fVar2);
    local_48 = (uint *)(in_ECX + 0x3e);
    local_4c = (undefined4 *)(in_ECX + 0x3a);
    FUN_00406030(fVar2);
    fVar17 = (float10)*(float *)(in_ECX + 0xc) + (float10)*(float *)(in_ECX + 0x14);
    local_84 = (float)*puVar1;
    local_70 = *(float *)(in_ECX + 0x42);
    fVar2 = (float)fVar17;
    fVar18 = (float10)fVar2;
    fVar21 = *(float *)(in_ECX + 0x10);
    fVar20 = *(float *)(in_ECX + 0x18);
    iVar13 = FUN_004d4db0();
    fVar10 = local_90;
    local_6c = local_90;
    fVar19 = (float)(((float10)iVar13 + fVar17) - (float10)local_e8);
    fVar4 = (float)((float10)*(float *)(in_ECX + 0x20) + extraout_ST1_06);
    local_68 = (float)local_98;
    local_64 = (float)*local_54;
    fVar9 = _DAT_0062f548 * *local_60;
    local_7c = (float)local_9c;
    local_78 = (float)*local_48;
    local_bc[0] = _DAT_0062f550 + _DAT_00628aac + (fVar2 - fVar9);
    fVar2 = local_60[1] * _DAT_0062f54c;
    uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + ((fVar21 + fVar20) - fVar2);
    local_bc[2] = (fVar19 - fVar9) + _DAT_00628aac + _DAT_0062f550;
    local_bc[3] = ((float)extraout_ST0_07 - fVar2) + _DAT_00628ab0 + _DAT_0062f554;
    local_bc[4] = (fVar19 - fVar9) + _DAT_00628aac + _DAT_0062f550;
    local_bc[5] = (fVar4 - fVar2) + _DAT_00628ab0 + _DAT_0062f554;
    local_bc[6] = ((float)fVar18 - fVar9) + _DAT_00628aac + _DAT_0062f550;
    local_bc[7] = _DAT_0062f554 + (fVar4 - fVar2) + _DAT_00628ab0;
    local_8c = (float)local_58;
    local_80 = fVar3;
    FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,fVar5,local_88,(float)iVar13,local_8c);
    iVar13 = FUN_004d4db0();
    fVar2 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
    local_6c = *local_44;
    local_80 = (float)*local_3c;
    fVar5 = ((float)iVar13 + fVar2) - fVar5;
    local_68 = (float)*local_40;
    local_7c = (float)*local_4c;
    fVar21 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
    local_64 = (float)local_98;
    local_70 = fVar10;
    local_78 = (float)local_9c;
    fVar2 = *(float *)(in_ECX + 0x1c) + fVar2;
    fVar20 = *(float *)(in_ECX + 0x20) + fVar21;
    fVar19 = _DAT_0062f548 * *local_60;
    local_bc[0] = _DAT_0062f550 + _DAT_00628aac + (fVar5 - fVar19);
    fVar4 = local_60[1] * _DAT_0062f54c;
    uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    local_bc[1] = _DAT_0062f554 + _DAT_00628ab0 + (fVar21 - fVar4);
    local_bc[2] = (fVar2 - fVar19) + _DAT_00628aac + _DAT_0062f550;
    local_bc[3] = (fVar21 - fVar4) + _DAT_00628ab0 + _DAT_0062f554;
    local_bc[4] = (fVar2 - fVar19) + _DAT_00628aac + _DAT_0062f550;
    local_bc[5] = (fVar20 - fVar4) + _DAT_00628ab0 + _DAT_0062f554;
    local_bc[6] = (fVar5 - fVar19) + _DAT_00628aac + _DAT_0062f550;
    local_bc[7] = _DAT_0062f554 + (fVar20 - fVar4) + _DAT_00628ab0;
    fVar20 = (float)(local_5c - iVar13);
    fVar19 = 0.0;
    iVar13 = local_88;
    fVar21 = local_8c;
    local_84 = fVar3;
  }
  FUN_00402210(iVar8,uVar7 & 0x100,uVar7 & 0x10,fVar19,iVar13,fVar20,fVar21);
  return;
}


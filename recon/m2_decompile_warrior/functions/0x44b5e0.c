// rea decompile_all
// name: FUN_0044b5e0
// address: 0x44b5e0
// body: available
// range: 0x44b5e0-0x44e6d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044b5e0(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int in_ECX;
  undefined4 *puVar12;
  int iVar13;
  uint uVar14;
  float10 extraout_ST0;
  float10 fVar15;
  float10 extraout_ST0_00;
  ushort uVar16;
  ushort uVar17;
  float fVar18;
  undefined4 *puVar19;
  undefined4 *local_e8;
  int local_e4;
  int local_e0;
  int local_dc;
  int local_d4;
  undefined4 *local_98 [4];
  undefined4 *local_88 [4];
  int local_78;
  undefined4 *local_74;
  undefined8 local_70;
  float *local_68;
  float *local_64;
  undefined8 local_60;
  undefined8 local_58;
  double local_50;
  undefined4 *local_44;
  undefined4 local_40;
  undefined4 *local_3c;
  float local_38;
  undefined4 *local_34;
  double local_30;
  float *local_24;
  undefined4 *local_20;
  float *local_1c;
  double local_18;
  undefined4 *local_c;
  
  if (((*(int *)(in_ECX + 0x250) != 8) && (*(int *)(in_ECX + 0x250) != 9)) ||
     (fVar18 = *(float *)(*(int *)(in_ECX + 0x2d8) + 0x270), fVar18 <= 0.0001)) {
    FUN_004415c0();
  }
  else if (*(char *)(in_ECX + 0x236) == '\0') {
    fVar5 = -*(float *)(in_ECX + 0x1c) * 0.5;
    iVar13 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
    iVar8 = *(int *)(in_ECX + 0x1f0) >> 10;
    local_78 = *(int *)(in_ECX + 0x28) + 0x1c0;
    local_50 = (double)CONCAT44(local_50._4_4_,iVar8);
    fVar6 = -*(float *)(in_ECX + 0x20) * 0.5;
    local_70 = (double)CONCAT44(fVar6,fVar5);
    fVar7 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x20) * 0.5;
    fVar4 = (float)*(int *)(in_ECX + 0x2d0);
    if (*(int *)(in_ECX + 0x2d0) < 0) {
      fVar4 = fVar4 + 4.2949673e+09;
    }
    fVar18 = fVar4 * fVar18 * 0.001 * (float)-*(int *)(in_ECX + 0x2b4);
    if (iVar13 != 0) {
      puVar12 = (undefined4 *)(in_ECX + 0x32);
      if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
        if (fVar18 == 0.0) {
          local_38 = fVar7 + fVar6;
        }
        else {
          fVar18 = (fVar18 * 3.1415927) / 180.0;
          fVar15 = (float10)FUN_00401740(fVar18);
          local_18 = (double)CONCAT44(local_18._4_4_,(float)fVar15);
          fVar15 = (float10)FUN_00401760(fVar18);
          fVar18 = -(float)fVar15;
          local_58 = (double)(local_70._4_4_ * (float)fVar15);
          local_60 = (double)((float)local_70 * (float)local_18._0_4_);
          local_18 = (double)(fVar18 * (float)local_70);
          iVar8 = (int)local_50._0_4_;
          local_70 = (double)fVar18;
        }
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_004019d0(iVar13,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,iVar8);
        return;
      }
      fVar5 = *(float *)(in_ECX + 0x1c) * 0.5 + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc)
              + fVar5;
      local_60 = (double)fVar5;
      local_dc = FUN_004d4db0();
      local_38 = fVar7 + local_70._4_4_;
      local_dc = (int)ROUND(fVar5) % local_dc;
      local_58 = (double)local_38;
      fVar18 = ROUND(local_38);
      iVar8 = FUN_004d4da0();
      local_d4 = (int)fVar18 % iVar8;
      if (local_dc < 0) {
        iVar9 = FUN_004d4db0();
        local_dc = local_dc + iVar9;
      }
      if (local_d4 < 0) {
        local_d4 = local_d4 + iVar8;
      }
      puVar2 = *(undefined4 **)(in_ECX + 0x20);
      iVar9 = local_dc + (int)ROUND(*(float *)(in_ECX + 0x1c));
      puVar1 = (undefined4 *)(int)ROUND((float)puVar2);
      iVar10 = local_d4 + (int)puVar1;
      iVar8 = FUN_004d4da0();
      if (iVar8 < iVar10) {
        iVar11 = FUN_004d4db0();
        local_1c = (float *)(in_ECX + 0x4e);
        if (iVar11 < iVar9) {
          fVar18 = (float)local_dc;
          fVar4 = ((float)iVar11 - fVar18) / *(float *)(in_ECX + 0x1c);
          local_70 = (double)local_d4;
          fVar5 = ((float)iVar8 - (float)local_d4) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          local_74 = (undefined4 *)(in_ECX + 0x4a);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          FUN_00406030(fVar5);
          local_20 = (undefined4 *)(in_ECX + 0x3e);
          FUN_00406030(fVar5);
          local_24 = (float *)(in_ECX + 0x36);
          FUN_00406030(fVar4);
          local_3c = (undefined4 *)(in_ECX + 0x3a);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          FUN_00406030(fVar5);
          local_98[0] = *(undefined4 **)(in_ECX + 0x42);
          local_88[0] = (undefined4 *)*puVar12;
          FUN_004d4db0();
          local_88[1] = local_44;
          iVar8 = FUN_004d4da0();
          local_98[3] = local_30._0_4_;
          local_98[2] = local_c;
          local_88[3] = local_50._0_4_;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_88[2] = puVar1;
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,fVar18,local_d4,(float)extraout_ST0_00,
                       (float)iVar8);
          iVar8 = FUN_004d4db0();
          local_98[1] = *(undefined4 **)(in_ECX + 0x46);
          local_88[0] = local_44;
          local_88[1] = (undefined4 *)*local_24;
          iVar11 = FUN_004d4da0();
          local_98[2] = local_18._0_4_;
          local_98[3] = local_c;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_88[2] = puVar2;
          local_88[3] = puVar1;
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,0,local_d4,(float)(iVar9 - iVar8),
                       (float)iVar11);
          iVar8 = FUN_004d4da0();
          local_88[0] = local_50._0_4_;
          local_98[0] = local_30._0_4_;
          iVar11 = FUN_004d4db0();
          local_98[1] = local_c;
          local_88[2] = (undefined4 *)local_40;
          local_98[2] = local_34;
          local_98[3] = (undefined4 *)*local_1c;
          local_88[3] = (undefined4 *)*local_20;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_50 = (double)CONCAT44(local_50._4_4_,iVar10 - iVar8);
          local_88[1] = puVar1;
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,fVar18,0,(float)iVar11,
                       (float)(iVar10 - iVar8));
          iVar8 = FUN_004d4db0();
          iVar11 = FUN_004d4da0();
          local_98[0] = local_c;
          local_98[1] = local_18._0_4_;
          local_98[2] = (undefined4 *)*local_74;
          local_88[2] = (undefined4 *)*local_3c;
          local_98[3] = local_34;
          local_88[3] = (undefined4 *)local_40;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          uVar17 = uVar16 & 0x10;
          puVar19 = (undefined4 *)(float)(iVar10 - iVar11);
          uVar16 = uVar16 & 0x100;
          puVar12 = (undefined4 *)(float)(iVar9 - iVar8);
          local_e0 = 0;
          fVar18 = 0.0;
          local_88[0] = puVar1;
          local_88[1] = puVar2;
          goto LAB_0044ca4c;
        }
        local_70 = (double)local_d4;
        fVar18 = ((float)iVar8 - (float)local_d4) / *(float *)(in_ECX + 0x20);
        FUN_00406030(fVar18);
        local_74 = (undefined4 *)(in_ECX + 0x4a);
        FUN_00406030(fVar18);
        local_20 = (undefined4 *)(in_ECX + 0x3e);
        FUN_00406030(fVar18);
        local_24 = (float *)(in_ECX + 0x36);
        local_3c = (undefined4 *)(in_ECX + 0x3a);
        FUN_00406030(fVar18);
        local_98[0] = *(undefined4 **)(in_ECX + 0x42);
        local_88[0] = (undefined4 *)*puVar12;
        local_98[1] = *(undefined4 **)(in_ECX + 0x46);
        local_88[1] = (undefined4 *)*local_24;
        iVar8 = FUN_004d4da0();
        local_88[2] = local_50._0_4_;
        local_88[3] = local_18._0_4_;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_30 = (double)CONCAT44(local_30._4_4_,(float)iVar9);
        fVar18 = (float)local_dc;
        local_98[3] = puVar2;
        FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,fVar18,local_d4,(float)iVar9,(float)iVar8);
        iVar8 = FUN_004d4da0();
        local_88[0] = local_18._0_4_;
        local_88[1] = local_50._0_4_;
        local_98[2] = (undefined4 *)*local_74;
        local_88[2] = (undefined4 *)*local_3c;
        local_98[3] = (undefined4 *)*local_1c;
        local_88[3] = (undefined4 *)*local_20;
        local_98[1] = local_e8;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_e0 = 0;
        puVar12 = local_30._0_4_;
        puVar19 = (undefined4 *)(float)(iVar10 - iVar8);
        local_98[0] = puVar2;
      }
      else {
        iVar8 = FUN_004d4db0();
        if (iVar9 <= iVar8) {
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,(float)local_dc,local_d4,(float)iVar9,
                       (float)iVar10);
          return;
        }
        fVar18 = ((float)iVar8 - (float)local_dc) / *(float *)(in_ECX + 0x1c);
        FUN_00406030(fVar18);
        local_1c = (float *)(in_ECX + 0x4e);
        local_74 = (undefined4 *)(in_ECX + 0x4a);
        FUN_00406030(fVar18);
        local_24 = (float *)(in_ECX + 0x36);
        FUN_00406030(fVar18);
        local_20 = (undefined4 *)(in_ECX + 0x3e);
        local_3c = (undefined4 *)(in_ECX + 0x3a);
        FUN_00406030(fVar18);
        local_88[0] = (undefined4 *)*puVar12;
        local_98[0] = *(undefined4 **)(in_ECX + 0x42);
        iVar8 = FUN_004d4db0();
        local_98[2] = local_18._0_4_;
        local_88[2] = local_50._0_4_;
        local_98[3] = (undefined4 *)*local_1c;
        local_88[3] = (undefined4 *)*local_20;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_30 = (double)CONCAT44(local_30._4_4_,(float)iVar10);
        local_88[1] = puVar2;
        FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,(float)local_dc,local_d4,(float)iVar8,
                     (float)iVar10);
        iVar8 = FUN_004d4db0();
        local_98[1] = *(undefined4 **)(in_ECX + 0x46);
        local_88[1] = (undefined4 *)*local_24;
        local_98[2] = (undefined4 *)*local_74;
        local_88[2] = (undefined4 *)*local_3c;
        local_98[3] = local_18._0_4_;
        local_98[0] = local_e8;
        local_88[3] = local_50._0_4_;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        puVar12 = (undefined4 *)(float)(iVar9 - iVar8);
        fVar18 = 0.0;
        local_e0 = local_d4;
        puVar19 = local_30._0_4_;
        local_88[0] = puVar2;
      }
      uVar17 = uVar16 & 0x10;
      uVar16 = uVar16 & 0x100;
      goto LAB_0044ca4c;
    }
  }
  else {
    puVar12 = (undefined4 *)(in_ECX + 0x42);
    uVar14 = 0;
    do {
      uVar3 = *puVar12;
      *(undefined4 *)((int)local_98 + uVar14) = puVar12[-4];
      *(undefined4 *)((int)local_88 + uVar14) = uVar3;
      FUN_004414d0();
      uVar14 = uVar14 + 4;
      puVar12 = puVar12 + 1;
    } while (uVar14 < 0x10);
    iVar8 = *(int *)(in_ECX + 0x1f0);
    fVar18 = -*(float *)(in_ECX + 0x1c) * 0.5;
    iVar13 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
    local_1c = (float *)(*(int *)(in_ECX + 0x28) + 0x1c0);
    local_60 = (double)CONCAT44(-*(float *)(in_ECX + 0x20) * 0.5,fVar18);
    fVar4 = *(float *)(in_ECX + 0x1c) * 0.5 + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    local_58 = (double)CONCAT44(*(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
                                *(float *)(in_ECX + 0x20) * 0.5,fVar4);
    fVar5 = (float)*(int *)(in_ECX + 0x2d0);
    if (*(int *)(in_ECX + 0x2d0) < 0) {
      fVar5 = fVar5 + 4.2949673e+09;
    }
    fVar5 = fVar5 * *(float *)(*(int *)(in_ECX + 0x2d8) + 0x270) * 0.001 *
            (float)-*(int *)(in_ECX + 0x2b4);
    if (iVar13 != 0) {
      iVar9 = *(int *)(in_ECX + 0x2c);
      if ((*(ushort *)(iVar9 + 6) & 0x200) == 0) {
        if (fVar5 != 0.0) {
          fVar18 = (fVar5 * 3.1415927) / 180.0;
          fVar15 = (float10)FUN_00401740(fVar18);
          local_18 = (double)CONCAT44(local_18._4_4_,(float)fVar15);
          fVar15 = (float10)FUN_00401760(fVar18);
          fVar18 = -(float)fVar15;
          local_70 = (double)fVar18;
          local_18 = (double)(fVar18 * (float)local_60);
          iVar9 = *(int *)(in_ECX + 0x2c);
          local_60 = (double)(local_60._4_4_ * (float)fVar15);
        }
        uVar16 = *(ushort *)(iVar9 + 6);
        FUN_004019d0(iVar13,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,iVar8 >> 10);
        return;
      }
      fVar4 = fVar4 + fVar18;
      local_50 = (double)fVar4;
      local_e4 = FUN_004d4db0();
      fVar18 = local_58._4_4_ + local_60._4_4_;
      local_e4 = (int)ROUND(fVar4) % local_e4;
      local_30 = (double)fVar18;
      iVar8 = FUN_004d4da0();
      local_e0 = (int)ROUND(fVar18) % iVar8;
      if (local_e4 < 0) {
        iVar9 = FUN_004d4db0();
        local_e4 = local_e4 + iVar9;
      }
      if (local_e0 < 0) {
        local_e0 = local_e0 + iVar8;
      }
      local_78 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_e4;
      iVar8 = (int)ROUND(*(float *)(in_ECX + 0x20));
      local_3c = (undefined4 *)(iVar8 + local_e0);
      iVar9 = FUN_004d4da0();
      if (iVar9 < iVar8 + local_e0) {
        iVar10 = FUN_004d4db0();
        if (iVar10 < local_78) {
          fVar18 = (float)local_e4;
          local_60 = (double)local_e4;
          fVar4 = ((float)iVar10 - fVar18) / *(float *)(in_ECX + 0x1c);
          local_58 = (double)local_e0;
          fVar5 = ((float)iVar9 - (float)local_e0) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          FUN_00406030(fVar5);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          FUN_00406030(fVar5);
          FUN_00406030(fVar4);
          FUN_00406030(fVar5);
          local_70 = (double)CONCAT44(local_70._4_4_,local_98[0]);
          FUN_004d4db0();
          local_70 = (double)CONCAT44(iVar8,(float)local_70);
          iVar9 = FUN_004d4da0();
          local_68 = local_24;
          local_64 = (float *)local_44;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,fVar18,local_e0,(float)extraout_ST0,
                       (float)iVar9);
          iVar9 = FUN_004d4db0();
          local_70._0_4_ = (float)iVar8;
          iVar8 = FUN_004d4da0();
          local_64 = local_24;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,0,local_e0,(float)(local_78 - iVar9),
                       (float)iVar8);
          iVar8 = FUN_004d4da0();
          iVar9 = FUN_004d4db0();
          local_68 = (float *)local_20;
          local_64 = (float *)local_98[3];
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,fVar18,0,(float)iVar9,
                       (float)((int)local_3c - iVar8));
          iVar9 = FUN_004d4db0();
          iVar8 = FUN_004d4da0();
          local_70 = (double)CONCAT44(local_e8,local_24);
          local_64 = (float *)local_20;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar8 = (int)local_3c - iVar8;
          fVar18 = 0.0;
          puVar12 = (undefined4 *)(float)(local_78 - iVar9);
        }
        else {
          local_58 = (double)local_e0;
          local_74 = (undefined4 *)(((float)iVar9 - (float)local_e0) / *(float *)(in_ECX + 0x20));
          FUN_00406030(local_74);
          FUN_00406030(local_74);
          FUN_00406030(local_74);
          FUN_00406030(local_74);
          iVar8 = FUN_004d4da0();
          local_68 = (float *)local_34;
          local_64 = (float *)local_40;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_44 = (undefined4 *)(float)local_78;
          fVar18 = (float)local_e4;
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,fVar18,local_e0,local_44,(float)iVar8);
          iVar8 = FUN_004d4da0();
          local_64 = (float *)local_98[3];
          local_70 = (double)CONCAT44(local_34,local_40);
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar8 = (int)local_3c - iVar8;
          puVar12 = local_44;
        }
        local_e0 = 0;
        puVar19 = (undefined4 *)(float)iVar8;
        local_68 = (float *)local_98[2];
      }
      else {
        iVar8 = FUN_004d4db0();
        if (local_78 <= iVar8) {
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,(float)local_e4,local_e0,(float)local_78,
                       (float)(int)local_3c);
          return;
        }
        local_60 = (double)local_e4;
        fVar18 = ((float)iVar8 - (float)local_e4) / *(float *)(in_ECX + 0x1c);
        FUN_00406030(fVar18);
        FUN_00406030(fVar18);
        FUN_00406030(fVar18);
        FUN_00406030(fVar18);
        local_70 = (double)CONCAT44(local_70._4_4_,local_98[0]);
        iVar8 = FUN_004d4db0();
        local_70 = (double)CONCAT44(local_e8,(float)local_70);
        local_68 = (float *)local_34;
        local_64 = (float *)local_98[3];
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_44 = (undefined4 *)(float)(int)local_3c;
        FUN_00402210(iVar13,uVar16 & 0x100,uVar16 & 0x10,(float)local_e4,local_e0,(float)iVar8,
                     local_44);
        iVar8 = FUN_004d4db0();
        local_70 = (double)CONCAT44(local_98[1],local_e8);
        local_68 = (float *)local_98[2];
        local_64 = (float *)local_34;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        puVar12 = (undefined4 *)(float)(local_78 - iVar8);
        fVar18 = 0.0;
        puVar19 = local_44;
      }
      uVar17 = uVar16 & 0x10;
      uVar16 = uVar16 & 0x100;
      local_98[2] = local_68;
LAB_0044ca4c:
      FUN_00402210(iVar13,uVar16,uVar17,fVar18,local_e0,puVar12,puVar19);
      return;
    }
  }
  return;
}


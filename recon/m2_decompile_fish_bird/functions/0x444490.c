// rea decompile_all
// name: FUN_00444490
// address: 0x444490
// body: available
// range: 0x444490-0x4444b5 inclusive
// range: 0x4444c0-0x44733c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00444490(void)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  undefined4 uVar4;
  ushort uVar5;
  int iVar6;
  int iVar7;
  int in_ECX;
  ushort uVar8;
  int iVar9;
  undefined4 *puVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  float10 fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  int local_f4;
  int local_cc;
  int local_c8;
  int local_88;
  float local_74 [4];
  float local_64;
  int local_60;
  float local_5c;
  float local_58;
  undefined4 local_50;
  undefined4 *local_4c;
  double local_48;
  float *local_3c;
  double local_38;
  undefined4 *local_2c;
  int local_28;
  int local_24;
  double local_20 [3];
  
  if (*(char *)(in_ECX + 0x236) == '\0') {
    iVar11 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
    local_60 = *(int *)(in_ECX + 0x28) + 0x1c0;
    iVar13 = *(int *)(in_ECX + 0x1f0) >> 10;
    local_48 = (double)CONCAT44(local_48._4_4_,iVar13);
    if (iVar11 == 0) {
      return;
    }
    pfVar1 = (float *)(in_ECX + 0x32);
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) != 0) {
      fVar2 = *(float *)(in_ECX + 0xc);
      fVar3 = *(float *)(in_ECX + 0x14);
      local_cc = FUN_004d4db0();
      fVar17 = *(float *)(in_ECX + 0x10);
      fVar16 = *(float *)(in_ECX + 0x18);
      local_cc = (int)ROUND(fVar2 + fVar3) % local_cc;
      iVar13 = FUN_004d4da0();
      local_88 = (int)ROUND(fVar17 + fVar16) % iVar13;
      if (local_cc < 0) {
        iVar6 = FUN_004d4db0();
        local_cc = local_cc + iVar6;
      }
      if (local_88 < 0) {
        local_88 = local_88 + iVar13;
      }
      fVar3 = *(float *)(in_ECX + 0x20);
      iVar6 = local_cc + (int)ROUND(*(float *)(in_ECX + 0x1c));
      fVar2 = (float)(int)ROUND(fVar3);
      iVar9 = local_88 + (int)fVar2;
      iVar13 = FUN_004d4da0();
      if (iVar13 < iVar9) {
        iVar7 = FUN_004d4db0();
        local_24 = in_ECX + 0x4e;
        if (iVar7 < iVar6) {
          fVar17 = (float)local_cc;
          fVar16 = ((float)iVar7 - fVar17) / *(float *)(in_ECX + 0x1c);
          local_20[0] = (double)local_88;
          fVar15 = ((float)iVar13 - (float)local_88) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar15);
          local_28 = in_ECX + 0x46;
          FUN_00406030(fVar16);
          local_5c = (float)(in_ECX + 0x4a);
          FUN_00406030(fVar15);
          FUN_00406030(fVar16);
          FUN_00406030(fVar15);
          local_2c = (undefined4 *)(in_ECX + 0x3e);
          FUN_00406030(fVar15);
          local_3c = (float *)(in_ECX + 0x36);
          FUN_00406030(fVar16);
          local_4c = (undefined4 *)(in_ECX + 0x3a);
          FUN_00406030(fVar15);
          FUN_00406030(fVar16);
          FUN_00406030(fVar15);
          local_74[0] = *pfVar1;
          iVar13 = FUN_004d4db0();
          local_74[1] = local_58;
          fVar14 = (float10)iVar13;
          iVar13 = FUN_004d4da0();
          local_74[3] = local_48._0_4_;
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_74[2] = fVar2;
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,fVar17,local_88,(float)fVar14,(float)iVar13
                      );
          iVar13 = FUN_004d4db0();
          local_74[0] = local_58;
          local_74[1] = *local_3c;
          iVar7 = FUN_004d4da0();
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_74[2] = fVar3;
          local_74[3] = fVar2;
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,0,local_88,(float)(iVar6 - iVar13),
                       (float)iVar7);
          iVar13 = FUN_004d4da0();
          local_74[0] = local_48._0_4_;
          iVar7 = FUN_004d4db0();
          local_74[2] = (float)local_50;
          local_74[3] = (float)*local_2c;
          local_48 = (double)CONCAT44(local_48._4_4_,iVar9 - iVar13);
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_74[1] = fVar2;
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,fVar17,0,(float)iVar7,
                       (float)(iVar9 - iVar13));
          iVar13 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          local_74[2] = (float)*local_4c;
          local_74[3] = (float)local_50;
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          uVar5 = uVar8 & 0x10;
          fVar17 = (float)(iVar9 - iVar7);
          uVar8 = uVar8 & 0x100;
          fVar16 = (float)(iVar6 - iVar13);
          local_f4 = 0;
          fVar15 = 0.0;
          local_74[0] = fVar2;
          local_74[1] = fVar3;
          goto LAB_00445810;
        }
        local_20[0] = (double)local_88;
        fVar2 = ((float)iVar13 - (float)local_88) / *(float *)(in_ECX + 0x20);
        FUN_00406030(fVar2);
        local_28 = in_ECX + 0x46;
        local_5c = (float)(in_ECX + 0x4a);
        FUN_00406030(fVar2);
        local_2c = (undefined4 *)(in_ECX + 0x3e);
        FUN_00406030(fVar2);
        local_3c = (float *)(in_ECX + 0x36);
        local_4c = (undefined4 *)(in_ECX + 0x3a);
        FUN_00406030(fVar2);
        local_74[0] = *pfVar1;
        local_74[1] = *local_3c;
        iVar13 = FUN_004d4da0();
        local_74[3] = local_64;
        local_74[2] = local_48._0_4_;
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_38 = (double)CONCAT44(local_38._4_4_,(float)iVar6);
        fVar15 = (float)local_cc;
        FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,fVar15,local_88,(float)iVar6,(float)iVar13);
        iVar13 = FUN_004d4da0();
        local_74[0] = local_64;
        local_74[1] = local_48._0_4_;
        local_74[2] = (float)*local_4c;
        local_74[3] = (float)*local_2c;
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_f4 = 0;
        fVar16 = local_38._0_4_;
        fVar17 = (float)(iVar9 - iVar13);
      }
      else {
        iVar13 = FUN_004d4db0();
        if (iVar6 <= iVar13) {
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,(float)local_cc,local_88,(float)iVar6,
                       (float)iVar9);
          return;
        }
        local_28 = in_ECX + 0x46;
        fVar2 = ((float)iVar13 - (float)local_cc) / *(float *)(in_ECX + 0x1c);
        FUN_00406030(fVar2);
        local_24 = in_ECX + 0x4e;
        local_5c = (float)(in_ECX + 0x4a);
        FUN_00406030(fVar2);
        local_3c = (float *)(in_ECX + 0x36);
        FUN_00406030(fVar2);
        local_2c = (undefined4 *)(in_ECX + 0x3e);
        local_4c = (undefined4 *)(in_ECX + 0x3a);
        FUN_00406030(fVar2);
        local_74[0] = *pfVar1;
        iVar13 = FUN_004d4db0();
        local_74[2] = local_48._0_4_;
        local_74[3] = (float)*local_2c;
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_38 = (double)CONCAT44(local_38._4_4_,(float)iVar9);
        local_74[1] = fVar3;
        FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,(float)local_cc,local_88,(float)iVar13,
                     (float)iVar9);
        iVar13 = FUN_004d4db0();
        local_74[1] = *local_3c;
        local_74[2] = (float)*local_4c;
        local_74[3] = local_48._0_4_;
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar16 = (float)(iVar6 - iVar13);
        fVar15 = 0.0;
        local_f4 = local_88;
        fVar17 = local_38._0_4_;
        local_74[0] = fVar3;
      }
      uVar5 = uVar8 & 0x10;
      uVar8 = uVar8 & 0x100;
      goto LAB_00445810;
    }
    if (*(float *)(in_ECX + 0x278) != 0.0) {
      fVar2 = (*(float *)(in_ECX + 0x278) * 3.1415927) / 180.0;
      fVar14 = (float10)FUN_00401740(fVar2);
      local_64 = (float)fVar14;
      FUN_00401760(fVar2);
      iVar13 = (int)local_48._0_4_;
    }
    uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
  }
  else {
    puVar10 = (undefined4 *)(in_ECX + 0x42);
    uVar12 = 0;
    do {
      uVar4 = *puVar10;
      *(undefined4 *)((int)local_74 + uVar12) = puVar10[-4];
      *(undefined4 *)((int)local_20 + uVar12) = uVar4;
      FUN_004414d0();
      uVar12 = uVar12 + 4;
      puVar10 = puVar10 + 1;
    } while (uVar12 < 0x10);
    iVar11 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
    local_2c = (undefined4 *)(*(int *)(in_ECX + 0x28) + 0x1c0);
    iVar13 = *(int *)(in_ECX + 0x1f0) >> 10;
    if (iVar11 == 0) {
      return;
    }
    iVar6 = *(int *)(in_ECX + 0x2c);
    if ((*(ushort *)(iVar6 + 6) & 0x200) != 0) {
      fVar2 = *(float *)(in_ECX + 0xc);
      fVar3 = *(float *)(in_ECX + 0x14);
      local_c8 = FUN_004d4db0();
      fVar17 = *(float *)(in_ECX + 0x10);
      fVar16 = *(float *)(in_ECX + 0x18);
      local_c8 = (int)ROUND(fVar2 + fVar3) % local_c8;
      iVar13 = FUN_004d4da0();
      local_f4 = (int)ROUND(fVar17 + fVar16) % iVar13;
      if (local_c8 < 0) {
        iVar6 = FUN_004d4db0();
        local_c8 = local_c8 + iVar6;
      }
      if (local_f4 < 0) {
        local_f4 = local_f4 + iVar13;
      }
      local_60 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_c8;
      puVar10 = (undefined4 *)((int)ROUND(*(float *)(in_ECX + 0x20)) + local_f4);
      local_4c = puVar10;
      iVar13 = FUN_004d4da0();
      if (iVar13 < (int)puVar10) {
        iVar6 = FUN_004d4db0();
        if (iVar6 < local_60) {
          fVar2 = (float)local_c8;
          local_38 = (double)local_c8;
          fVar3 = ((float)iVar6 - fVar2) / *(float *)(in_ECX + 0x1c);
          local_48 = (double)local_f4;
          fVar17 = ((float)iVar13 - (float)local_f4) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar17);
          FUN_00406030(fVar3);
          FUN_00406030(fVar17);
          FUN_00406030(fVar3);
          FUN_00406030(fVar17);
          FUN_00406030(fVar17);
          FUN_00406030(fVar3);
          FUN_00406030(fVar17);
          FUN_00406030(fVar3);
          FUN_00406030(fVar17);
          iVar13 = FUN_004d4db0();
          fVar14 = (float10)iVar13;
          iVar13 = FUN_004d4da0();
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,fVar2,local_f4,(float)fVar14,(float)iVar13)
          ;
          iVar13 = FUN_004d4db0();
          iVar6 = FUN_004d4da0();
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,0,local_f4,(float)(local_60 - iVar13),
                       (float)iVar6);
          iVar13 = FUN_004d4da0();
          iVar6 = FUN_004d4db0();
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,fVar2,0,(float)iVar6,
                       (float)((int)local_4c - iVar13));
          iVar13 = FUN_004d4db0();
          iVar6 = FUN_004d4da0();
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar17 = (float)((int)local_4c - iVar6);
          uVar5 = uVar8 & 0x10;
          uVar8 = uVar8 & 0x100;
          fVar16 = (float)(local_60 - iVar13);
          local_f4 = 0;
          fVar15 = 0.0;
          goto LAB_00445810;
        }
        local_48 = (double)local_f4;
        local_5c = ((float)iVar13 - (float)local_f4) / *(float *)(in_ECX + 0x20);
        FUN_00406030(local_5c);
        FUN_00406030(local_5c);
        FUN_00406030(local_5c);
        FUN_00406030(local_5c);
        iVar13 = FUN_004d4da0();
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_58 = (float)local_60;
        fVar15 = (float)local_c8;
        FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,fVar15,local_f4,local_58,(float)iVar13);
        iVar13 = FUN_004d4da0();
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_f4 = 0;
        fVar16 = local_58;
        fVar17 = (float)((int)local_4c - iVar13);
      }
      else {
        iVar13 = FUN_004d4db0();
        if (local_60 <= iVar13) {
          uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,(float)local_c8,local_f4,(float)local_60,
                       (float)(int)local_4c);
          return;
        }
        local_38 = (double)local_c8;
        fVar2 = ((float)iVar13 - (float)local_c8) / *(float *)(in_ECX + 0x1c);
        FUN_00406030(fVar2);
        FUN_00406030(fVar2);
        FUN_00406030(fVar2);
        FUN_00406030(fVar2);
        iVar13 = FUN_004d4db0();
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_58 = (float)(int)local_4c;
        FUN_00402210(iVar11,uVar8 & 0x100,uVar8 & 0x10,(float)local_c8,local_f4,(float)iVar13,
                     local_58);
        iVar13 = FUN_004d4db0();
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar16 = (float)(local_60 - iVar13);
        fVar15 = 0.0;
        fVar17 = local_58;
      }
      uVar5 = uVar8 & 0x10;
      uVar8 = uVar8 & 0x100;
LAB_00445810:
      FUN_00402210(iVar11,uVar8,uVar5,fVar15,local_f4,fVar16,fVar17);
      return;
    }
    if (*(float *)(in_ECX + 0x278) != 0.0) {
      fVar2 = (*(float *)(in_ECX + 0x278) * 3.1415927) / 180.0;
      fVar14 = (float10)FUN_00401740(fVar2);
      local_64 = (float)fVar14;
      FUN_00401760(fVar2);
      iVar6 = *(int *)(in_ECX + 0x2c);
    }
    uVar8 = *(ushort *)(iVar6 + 6);
  }
  FUN_004019d0(iVar11,uVar8 & 0x80,uVar8 & 0x100,uVar8 & 0x10,iVar13);
  return;
}


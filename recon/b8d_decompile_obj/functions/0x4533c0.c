// rea decompile_all
// name: FUN_004533c0
// address: 0x4533c0
// body: available
// range: 0x4533c0-0x4562bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004533c0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  short sVar6;
  short sVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int in_ECX;
  ushort uVar12;
  int iVar13;
  int iVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  int local_d4;
  int local_ac;
  int local_a8;
  int local_70;
  
  if (*(char *)(in_ECX + 0x1ee) == '\0') {
    if ((*(char *)(in_ECX + 0x1ec) == '\0') || (*(char *)(in_ECX + 0x1ed) != '\0')) {
      FUN_00406380();
      return;
    }
    sVar6 = *(short *)(in_ECX + 0x1e6);
    fVar17 = (float)*(int *)(in_ECX + 0x1f0);
    if (*(int *)(in_ECX + 0x1f0) < 0) {
      fVar17 = fVar17 + 4.2949673e+09;
    }
    fVar16 = (float)*(int *)(in_ECX + 0x1e8);
    if (*(int *)(in_ECX + 0x1e8) < 0) {
      fVar16 = fVar16 + 4.2949673e+09;
    }
    iVar9 = DAT_00628aec * 0x343fd + 0x269ec3;
    sVar7 = *(short *)(in_ECX + 0x1e4);
    fVar15 = (float)*(int *)(in_ECX + 0x1f0);
    if (*(int *)(in_ECX + 0x1f0) < 0) {
      fVar15 = fVar15 + 4.2949673e+09;
    }
    fVar1 = (float)*(int *)(in_ECX + 0x1e8);
    if (*(int *)(in_ECX + 0x1e8) < 0) {
      fVar1 = fVar1 + 4.2949673e+09;
    }
    DAT_00628aec = iVar9 * 0x343fd + 0x269ec3;
    iVar10 = *(int *)(in_ECX + 0x2c);
    iVar14 = *(int *)(iVar10 + 8);
    iVar13 = DAT_00628aec >> 0x10;
    fVar2 = *(float *)(in_ECX + 0xc);
    fVar3 = *(float *)(in_ECX + 0x10);
    if (iVar14 == 0) {
      return;
    }
    fVar4 = *(float *)(in_ECX + 0x14);
    if ((*(ushort *)(iVar10 + 6) & 0x200) == 0) {
      uVar8 = *(ushort *)(iVar10 + 6);
      FUN_004019d0(iVar14,uVar8 & 0x80,uVar8 & 0x100,uVar8 & 0x10,0);
      return;
    }
    local_d4 = FUN_004d4db0();
    fVar5 = *(float *)(in_ECX + 0x18);
    local_d4 = (int)ROUND((float)iVar13 * ((fVar15 * (float)(int)sVar7) / fVar1) * 0.01 *
                          3.0517578e-05 + fVar2 + fVar4) % local_d4;
    iVar10 = FUN_004d4da0();
    local_70 = (int)ROUND(fVar3 + (float)(iVar9 >> 0x10) *
                                  ((fVar17 * (float)(int)sVar6) / fVar16) * 0.01 * 3.0517578e-05 +
                          fVar5) % iVar10;
    if (local_d4 < 0) {
      iVar9 = FUN_004d4db0();
      local_d4 = local_d4 + iVar9;
    }
    if (local_70 < 0) {
      local_70 = local_70 + iVar10;
    }
    iVar9 = local_d4 + (int)ROUND(*(float *)(in_ECX + 0x1c));
    iVar13 = local_70 + (int)ROUND(*(float *)(in_ECX + 0x20));
    iVar10 = FUN_004d4da0();
    if (iVar13 <= iVar10) {
      iVar10 = FUN_004d4db0();
      if (iVar9 <= iVar10) {
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        uVar12 = uVar8 & 0x10;
        fVar17 = (float)iVar13;
        fVar16 = (float)iVar9;
        fVar15 = (float)local_d4;
        uVar8 = uVar8 & 0x100;
        goto LAB_0045487a;
      }
      fVar17 = ((float)iVar10 - (float)local_d4) / *(float *)(in_ECX + 0x1c);
      FUN_00406030(fVar17);
      FUN_00406030(fVar17);
      FUN_00406030(fVar17);
      FUN_00406030(fVar17);
      iVar10 = FUN_004d4db0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar17 = (float)iVar13;
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,(float)local_d4,local_70,(float)iVar10,fVar17);
      iVar10 = FUN_004d4db0();
      iVar9 = iVar9 - iVar10;
      local_a8 = local_70;
      goto LAB_00454848;
    }
    iVar11 = FUN_004d4db0();
    if (iVar11 < iVar9) {
      fVar17 = (float)local_d4;
      fVar16 = ((float)iVar11 - fVar17) / *(float *)(in_ECX + 0x1c);
      fVar15 = ((float)iVar10 - (float)local_70) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,fVar17,local_70,(float)iVar10,(float)iVar11);
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,0,local_70,(float)(iVar9 - iVar10),
                   (float)iVar11);
      iVar10 = FUN_004d4da0();
      iVar11 = FUN_004d4db0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,fVar17,0,(float)iVar11,(float)(iVar13 - iVar10)
                  );
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      iVar13 = iVar13 - iVar11;
      fVar16 = (float)(iVar9 - iVar10);
      fVar15 = 0.0;
      goto LAB_004543b0;
    }
    fVar17 = ((float)iVar10 - (float)local_70) / *(float *)(in_ECX + 0x20);
    FUN_00406030(fVar17);
    FUN_00406030(fVar17);
    FUN_00406030(fVar17);
    FUN_00406030(fVar17);
    iVar10 = FUN_004d4da0();
    uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar16 = (float)iVar9;
    fVar15 = (float)local_d4;
    FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,fVar15,local_70,fVar16,(float)iVar10);
    iVar9 = FUN_004d4da0();
    uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar17 = (float)(iVar13 - iVar9);
    local_a8 = 0;
LAB_00454855:
    local_70 = local_a8;
  }
  else {
    if (*(uint *)(in_ECX + 0x1f0) < 0xfa1) {
      return;
    }
    iVar9 = *(int *)(in_ECX + 0x2c);
    iVar14 = *(int *)(iVar9 + 8);
    if (iVar14 == 0) {
      return;
    }
    fVar17 = *(float *)(in_ECX + 0x1d8);
    fVar16 = *(float *)(in_ECX + 0x14);
    if ((*(ushort *)(iVar9 + 6) & 0x200) == 0) {
      uVar8 = *(ushort *)(iVar9 + 6);
      FUN_004019d0(iVar14,uVar8 & 0x80,uVar8 & 0x100,uVar8 & 0x10,0);
      return;
    }
    local_ac = FUN_004d4db0();
    fVar15 = *(float *)(in_ECX + 0x1dc);
    fVar1 = *(float *)(in_ECX + 0x18);
    local_ac = (int)ROUND(fVar17 + fVar16) % local_ac;
    iVar9 = FUN_004d4da0();
    local_a8 = (int)ROUND(fVar15 + fVar1) % iVar9;
    if (local_ac < 0) {
      iVar10 = FUN_004d4db0();
      local_ac = local_ac + iVar10;
    }
    if (local_a8 < 0) {
      local_a8 = local_a8 + iVar9;
    }
    iVar9 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_ac;
    iVar13 = local_a8 + (int)ROUND(*(float *)(in_ECX + 0x20));
    iVar10 = FUN_004d4da0();
    if (iVar13 <= iVar10) {
      iVar10 = FUN_004d4db0();
      if (iVar9 <= iVar10) {
        uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,(float)local_ac,local_a8,(float)iVar9,
                     (float)iVar13);
        return;
      }
      fVar17 = ((float)iVar10 - (float)local_ac) / *(float *)(in_ECX + 0x1c);
      FUN_00406030(fVar17);
      FUN_00406030(fVar17);
      FUN_00406030(fVar17);
      FUN_00406030(fVar17);
      iVar10 = FUN_004d4db0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar17 = (float)iVar13;
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,(float)local_ac,local_a8,(float)iVar10,fVar17);
      iVar10 = FUN_004d4db0();
      iVar9 = iVar9 - iVar10;
LAB_00454848:
      fVar16 = (float)iVar9;
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar15 = 0.0;
      goto LAB_00454855;
    }
    iVar11 = FUN_004d4db0();
    if (iVar11 < iVar9) {
      fVar17 = (float)local_ac;
      fVar16 = ((float)iVar11 - fVar17) / *(float *)(in_ECX + 0x1c);
      fVar15 = ((float)iVar10 - (float)local_a8) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      FUN_00406030(fVar16);
      FUN_00406030(fVar15);
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,fVar17,local_a8,(float)iVar10,(float)iVar11);
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,0,local_a8,(float)(iVar9 - iVar10),
                   (float)iVar11);
      iVar10 = FUN_004d4da0();
      iVar11 = FUN_004d4db0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,fVar17,0,(float)iVar11,(float)(iVar13 - iVar10)
                  );
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      uVar12 = uVar8 & 0x10;
      fVar17 = (float)(iVar13 - iVar11);
      fVar16 = (float)(iVar9 - iVar10);
      local_70 = 0;
      fVar15 = 0.0;
      uVar8 = uVar8 & 0x100;
      goto LAB_0045487a;
    }
    fVar17 = ((float)iVar10 - (float)local_a8) / *(float *)(in_ECX + 0x20);
    FUN_00406030(fVar17);
    FUN_00406030(fVar17);
    FUN_00406030(fVar17);
    FUN_00406030(fVar17);
    iVar10 = FUN_004d4da0();
    uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar16 = (float)iVar9;
    fVar15 = (float)local_ac;
    FUN_00402210(iVar14,uVar8 & 0x100,uVar8 & 0x10,fVar15,local_a8,fVar16,(float)iVar10);
    iVar9 = FUN_004d4da0();
    iVar13 = iVar13 - iVar9;
LAB_004543b0:
    fVar17 = (float)iVar13;
    uVar8 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    local_70 = 0;
  }
  uVar12 = uVar8 & 0x10;
  uVar8 = uVar8 & 0x100;
LAB_0045487a:
  FUN_00402210(iVar14,uVar8,uVar12,fVar15,local_70,fVar16,fVar17);
  return;
}


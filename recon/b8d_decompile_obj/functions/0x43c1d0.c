// rea decompile_all
// name: FUN_0043c1d0
// address: 0x43c1d0
// body: available
// range: 0x43c1d0-0x43d94c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043c1d0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  ushort uVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int in_ECX;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float fVar12;
  float fVar13;
  float fVar14;
  int local_ec;
  int local_88;
  
  if (*(char *)(in_ECX + 0x254) == '\0') {
    return;
  }
  FUN_004415c0();
  iVar5 = *(int *)(*(int *)(in_ECX + 0x270) + 0xa4);
  if (iVar5 == 0) {
    return;
  }
  if (*(char *)(in_ECX + 0x255) == '\0') {
    return;
  }
  iVar5 = *(int *)(iVar5 + 0x84);
  iVar8 = FUN_004d4db0();
  fVar6 = (float)iVar8;
  iVar8 = FUN_004d4da0();
  fVar7 = (float)iVar8;
  iVar8 = FUN_004d4db0();
  iVar9 = FUN_004d4da0();
  fVar14 = *(float *)(in_ECX + 0x1c0);
  fVar13 = *(float *)(in_ECX + 0xc);
  fVar12 = *(float *)(in_ECX + 0x1c8);
  iVar10 = FUN_004d4da0();
  fVar1 = *(float *)(in_ECX + 0x1c4);
  fVar2 = *(float *)(in_ECX + 0x10);
  fVar3 = *(float *)(in_ECX + 0x1cc);
  if (iVar5 == 0) {
    return;
  }
  if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
    uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    FUN_004019d0(iVar5,uVar4 & 0x80,uVar4 & 0x100,uVar4 & 0x10,0);
    return;
  }
  local_ec = FUN_004d4db0();
  local_ec = (int)ROUND((float)((float10)fVar12 * extraout_ST0 + (float10)fVar14 + (float10)fVar13)
                        + -(float)iVar8 * 0.5) % local_ec;
  iVar8 = FUN_004d4da0();
  local_88 = (int)ROUND((float)((float10)fVar1 + (float10)fVar2 + (float10)fVar3 +
                               extraout_ST0_00 * (float10)iVar10) +
                        (float)(-(float10)iVar9 * extraout_ST0)) % iVar8;
  if (local_ec < 0) {
    iVar9 = FUN_004d4db0();
    local_ec = local_ec + iVar9;
  }
  if (local_88 < 0) {
    local_88 = local_88 + iVar8;
  }
  iVar8 = (int)ROUND(fVar6) + local_ec;
  iVar9 = (int)ROUND(fVar7) + local_88;
  iVar10 = FUN_004d4da0();
  if (iVar10 < iVar9) {
    iVar11 = FUN_004d4db0();
    if (iVar11 < iVar8) {
      fVar14 = (float)local_ec;
      fVar6 = ((float)iVar11 - fVar14) / fVar6;
      fVar7 = ((float)iVar10 - (float)local_88) / fVar7;
      FUN_00406030(fVar7);
      FUN_00406030(fVar6);
      FUN_00406030(fVar7);
      FUN_00406030(fVar6);
      FUN_00406030(fVar7);
      FUN_00406030(fVar7);
      FUN_00406030(fVar6);
      FUN_00406030(fVar7);
      FUN_00406030(fVar6);
      FUN_00406030(fVar7);
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,fVar14,local_88,(float)iVar10,(float)iVar11);
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,0,local_88,(float)(iVar8 - iVar10),(float)iVar11
                  );
      iVar10 = FUN_004d4da0();
      iVar11 = FUN_004d4db0();
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,fVar14,0,(float)iVar11,(float)(iVar9 - iVar10));
      iVar10 = FUN_004d4db0();
      iVar11 = FUN_004d4da0();
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar14 = (float)(iVar9 - iVar11);
      fVar13 = (float)(iVar8 - iVar10);
      local_88 = 0;
      fVar12 = 0.0;
    }
    else {
      fVar7 = ((float)iVar10 - (float)local_88) / fVar7;
      FUN_00406030(fVar7);
      FUN_00406030(fVar7);
      FUN_00406030(fVar7);
      FUN_00406030(fVar7);
      iVar10 = FUN_004d4da0();
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar13 = (float)iVar8;
      fVar12 = (float)local_ec;
      FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,fVar12,local_88,fVar13,(float)iVar10);
      iVar8 = FUN_004d4da0();
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar14 = (float)(iVar9 - iVar8);
      local_88 = 0;
    }
  }
  else {
    iVar10 = FUN_004d4db0();
    if (iVar8 <= iVar10) {
      uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,(float)local_ec,local_88,(float)iVar8,
                   (float)iVar9);
      return;
    }
    fVar6 = ((float)iVar10 - (float)local_ec) / fVar6;
    FUN_00406030(fVar6);
    FUN_00406030(fVar6);
    FUN_00406030(fVar6);
    FUN_00406030(fVar6);
    iVar10 = FUN_004d4db0();
    uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar14 = (float)iVar9;
    FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,(float)local_ec,local_88,(float)iVar10,fVar14);
    iVar9 = FUN_004d4db0();
    uVar4 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar13 = (float)(iVar8 - iVar9);
    fVar12 = 0.0;
  }
  FUN_00402210(iVar5,uVar4 & 0x100,uVar4 & 0x10,fVar12,local_88,fVar13,fVar14);
  return;
}


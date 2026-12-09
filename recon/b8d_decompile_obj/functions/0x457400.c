// rea decompile_all
// name: FUN_00457400
// address: 0x457400
// body: available
// range: 0x457400-0x458dac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00457400(void)

{
  ushort uVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int in_ECX;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  float10 extraout_ST0;
  float fVar13;
  float fVar14;
  float fVar15;
  int local_d0;
  int local_ac;
  
  fVar15 = *(float *)(in_ECX + 0xc);
  fVar14 = *(float *)(in_ECX + 0x10);
  fVar3 = (float)*(int *)(in_ECX + 0x1ec) / 200.0;
  fVar13 = *(float *)(in_ECX + 0x1e8);
  fVar10 = (float10)FUN_005dedd0();
  fVar11 = (float10)FUN_005def00();
  fVar12 = (float10)FUN_005dedd0();
  iVar2 = *(int *)(in_ECX + 0x1e4);
  iVar6 = FUN_004d4db0();
  fVar4 = (float)iVar6;
  iVar6 = FUN_004d4da0();
  fVar5 = (float)iVar6;
  iVar6 = FUN_004d4da0();
  fVar13 = (fVar13 * 180.0) / 3.1415927;
  if (iVar2 == 0) {
    FUN_00406380();
    return;
  }
  iVar7 = *(int *)(in_ECX + 0x2c);
  if ((*(ushort *)(iVar7 + 6) & 0x200) == 0) {
    if (fVar13 != 0.0) {
      fVar15 = (fVar13 * 3.1415927) / 180.0;
      FUN_00401740(fVar15);
      FUN_00401760(fVar15);
    }
    uVar1 = *(ushort *)(iVar7 + 6);
    FUN_004019d0(iVar2,uVar1 & 0x80,uVar1 & 0x100,uVar1 & 0x10,0);
    FUN_00406380();
    return;
  }
  local_d0 = FUN_004d4db0();
  local_d0 = (int)ROUND((float)fVar11 * 50.0 * (float)fVar10 * fVar3 + fVar15 + 0.0) % local_d0;
  iVar7 = FUN_004d4da0();
  local_ac = (int)ROUND(-(float)iVar6 * 0.5 + (float)fVar12 * 50.0 * (float)fVar10 * fVar3 + fVar14)
             % iVar7;
  if (local_d0 < 0) {
    iVar6 = FUN_004d4db0();
    local_d0 = local_d0 + iVar6;
  }
  if (local_ac < 0) {
    local_ac = local_ac + iVar7;
  }
  iVar6 = (int)ROUND(fVar4) + local_d0;
  iVar7 = (int)ROUND(fVar5) + local_ac;
  iVar8 = FUN_004d4da0();
  if (iVar8 < iVar7) {
    iVar9 = FUN_004d4db0();
    if (iVar9 < iVar6) {
      fVar15 = (float)local_d0;
      fVar4 = ((float)iVar9 - fVar15) / fVar4;
      fVar5 = ((float)iVar8 - (float)local_ac) / fVar5;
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
      FUN_004d4db0();
      iVar8 = FUN_004d4da0();
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,fVar15,local_ac,(float)extraout_ST0,(float)iVar8
                  );
      iVar8 = FUN_004d4db0();
      iVar9 = FUN_004d4da0();
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,0,local_ac,(float)(iVar6 - iVar8),(float)iVar9);
      iVar8 = FUN_004d4da0();
      iVar9 = FUN_004d4db0();
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,fVar15,0,(float)iVar9,(float)(iVar7 - iVar8));
      iVar8 = FUN_004d4db0();
      iVar9 = FUN_004d4da0();
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar15 = (float)(iVar7 - iVar9);
      fVar14 = (float)(iVar6 - iVar8);
      local_ac = 0;
      fVar13 = 0.0;
    }
    else {
      fVar5 = ((float)iVar8 - (float)local_ac) / fVar5;
      FUN_00406030(fVar5);
      FUN_00406030(fVar5);
      FUN_00406030(fVar5);
      FUN_00406030(fVar5);
      iVar8 = FUN_004d4da0();
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar14 = (float)iVar6;
      fVar13 = (float)local_d0;
      FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,fVar13,local_ac,fVar14,(float)iVar8);
      iVar6 = FUN_004d4da0();
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar15 = (float)(iVar7 - iVar6);
      local_ac = 0;
    }
  }
  else {
    iVar8 = FUN_004d4db0();
    if (iVar6 <= iVar8) {
      uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,(float)local_d0,local_ac,(float)iVar6,
                   (float)iVar7);
      FUN_00406380();
      return;
    }
    fVar4 = ((float)iVar8 - (float)local_d0) / fVar4;
    FUN_00406030(fVar4);
    FUN_00406030(fVar4);
    FUN_00406030(fVar4);
    FUN_00406030(fVar4);
    iVar8 = FUN_004d4db0();
    uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar15 = (float)iVar7;
    FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,(float)local_d0,local_ac,(float)iVar8,fVar15);
    iVar7 = FUN_004d4db0();
    uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar14 = (float)(iVar6 - iVar7);
    fVar13 = 0.0;
  }
  FUN_00402210(iVar2,uVar1 & 0x100,uVar1 & 0x10,fVar13,local_ac,fVar14,fVar15);
  FUN_00406380();
  return;
}


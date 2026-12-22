// rea decompile_all
// name: FUN_00459450
// address: 0x459450
// body: available
// range: 0x459450-0x45acfc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00459450(void)

{
  undefined1 uVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int in_ECX;
  float10 fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  int local_c4;
  float local_a8;
  float local_a4;
  int local_a0;
  
  local_a8 = *(float *)(in_ECX + 0xc);
  local_a4 = *(float *)(in_ECX + 0x10);
  if (*(int *)(in_ECX + 0x1c8) != 0) {
    fVar8 = (float10)FUN_005def00();
    local_a8 = (float)fVar8 * *(float *)(in_ECX + 0x1d0) + local_a8;
  }
  if (*(int *)(in_ECX + 0x1cc) != 0) {
    fVar8 = (float10)FUN_005def00();
    local_a4 = (float)fVar8 * *(float *)(in_ECX + 0x1d4) + local_a4;
  }
  iVar4 = *(int *)(in_ECX + 0x2c);
  uVar1 = *(undefined1 *)(iVar4 + 0x13a);
  iVar3 = *(int *)(iVar4 + 8);
  if (iVar3 == 0) {
    return;
  }
  if ((*(ushort *)(iVar4 + 6) & 0x200) == 0) {
    if (*(float *)(in_ECX + 0x24) != 0.0) {
      fVar11 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
      FUN_00401740(fVar11);
      FUN_00401760(fVar11);
      iVar4 = *(int *)(in_ECX + 0x2c);
    }
    uVar2 = *(ushort *)(iVar4 + 6);
    FUN_004019d0(iVar3,uVar2 & 0x80,uVar2 & 0x100,uVar2 & 0x10,uVar1);
    return;
  }
  fVar11 = *(float *)(in_ECX + 0x14);
  local_c4 = FUN_004d4db0();
  fVar10 = *(float *)(in_ECX + 0x18);
  local_c4 = (int)ROUND(local_a8 + fVar11) % local_c4;
  iVar4 = FUN_004d4da0();
  local_a0 = (int)ROUND(local_a4 + fVar10) % iVar4;
  if (local_c4 < 0) {
    iVar5 = FUN_004d4db0();
    local_c4 = local_c4 + iVar5;
  }
  if (local_a0 < 0) {
    local_a0 = local_a0 + iVar4;
  }
  iVar4 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_c4;
  iVar5 = (int)ROUND(*(float *)(in_ECX + 0x20)) + local_a0;
  iVar6 = FUN_004d4da0();
  if (iVar6 < iVar5) {
    iVar7 = FUN_004d4db0();
    if (iVar7 < iVar4) {
      fVar11 = (float)local_c4;
      fVar10 = ((float)iVar7 - fVar11) / *(float *)(in_ECX + 0x1c);
      fVar9 = ((float)iVar6 - (float)local_a0) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar9);
      FUN_00406030(fVar10);
      FUN_00406030(fVar9);
      FUN_00406030(fVar10);
      FUN_00406030(fVar9);
      FUN_00406030(fVar9);
      FUN_00406030(fVar10);
      FUN_00406030(fVar9);
      FUN_00406030(fVar10);
      FUN_00406030(fVar9);
      iVar6 = FUN_004d4db0();
      fVar8 = (float10)iVar6;
      iVar6 = FUN_004d4da0();
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,fVar11,local_a0,(float)fVar8,(float)iVar6);
      iVar6 = FUN_004d4db0();
      iVar7 = FUN_004d4da0();
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,0,local_a0,(float)(iVar4 - iVar6),(float)iVar7);
      iVar6 = FUN_004d4da0();
      iVar7 = FUN_004d4db0();
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,fVar11,0,(float)iVar7,(float)(iVar5 - iVar6));
      iVar6 = FUN_004d4db0();
      iVar7 = FUN_004d4da0();
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar11 = (float)(iVar5 - iVar7);
      fVar10 = (float)(iVar4 - iVar6);
      local_a0 = 0;
      fVar9 = 0.0;
    }
    else {
      fVar11 = ((float)iVar6 - (float)local_a0) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar11);
      FUN_00406030(fVar11);
      FUN_00406030(fVar11);
      FUN_00406030(fVar11);
      iVar6 = FUN_004d4da0();
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar10 = (float)iVar4;
      fVar9 = (float)local_c4;
      FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,fVar9,local_a0,fVar10,(float)iVar6);
      iVar4 = FUN_004d4da0();
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar11 = (float)(iVar5 - iVar4);
      local_a0 = 0;
    }
  }
  else {
    iVar6 = FUN_004d4db0();
    if (iVar4 <= iVar6) {
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,(float)local_c4,local_a0,(float)iVar4,
                   (float)iVar5);
      return;
    }
    fVar11 = ((float)iVar6 - (float)local_c4) / *(float *)(in_ECX + 0x1c);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    iVar6 = FUN_004d4db0();
    uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar11 = (float)iVar5;
    FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,(float)local_c4,local_a0,(float)iVar6,fVar11);
    iVar5 = FUN_004d4db0();
    uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar10 = (float)(iVar4 - iVar5);
    fVar9 = 0.0;
  }
  FUN_00402210(iVar3,uVar2 & 0x100,uVar2 & 0x10,fVar9,local_a0,fVar10,fVar11);
  return;
}


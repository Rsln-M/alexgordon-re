// rea decompile_all
// name: FUN_00476150
// address: 0x476150
// body: available
// range: 0x476150-0x4778bc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00476150(void)

{
  float fVar1;
  undefined1 uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int in_ECX;
  float10 fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  int local_ac;
  int local_94;
  
  iVar5 = *(int *)(in_ECX + 0x2c);
  uVar2 = *(undefined1 *)(iVar5 + 0x13a);
  iVar4 = *(int *)(iVar5 + 8);
  if (iVar4 == 0) {
    return;
  }
  if ((*(ushort *)(iVar5 + 6) & 0x200) == 0) {
    if (*(float *)(in_ECX + 0x228) != 0.0) {
      fVar12 = (*(float *)(in_ECX + 0x228) * 3.1415927) / 180.0;
      FUN_00401740(fVar12);
      FUN_00401760(fVar12);
      iVar5 = *(int *)(in_ECX + 0x2c);
    }
    uVar3 = *(ushort *)(iVar5 + 6);
    FUN_004019d0(iVar4,uVar3 & 0x80,uVar3 & 0x100,uVar3 & 0x10,uVar2);
    return;
  }
  fVar12 = *(float *)(in_ECX + 0xc);
  fVar11 = *(float *)(in_ECX + 0x14);
  local_ac = FUN_004d4db0();
  fVar10 = *(float *)(in_ECX + 0x10);
  fVar1 = *(float *)(in_ECX + 0x18);
  local_ac = (int)ROUND(fVar12 + fVar11) % local_ac;
  iVar5 = FUN_004d4da0();
  local_94 = (int)ROUND(fVar10 + fVar1) % iVar5;
  if (local_ac < 0) {
    iVar6 = FUN_004d4db0();
    local_ac = local_ac + iVar6;
  }
  if (local_94 < 0) {
    local_94 = local_94 + iVar5;
  }
  iVar5 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_ac;
  iVar6 = (int)ROUND(*(float *)(in_ECX + 0x20)) + local_94;
  iVar7 = FUN_004d4da0();
  if (iVar7 < iVar6) {
    iVar8 = FUN_004d4db0();
    if (iVar8 < iVar5) {
      fVar12 = (float)local_ac;
      fVar11 = ((float)iVar8 - fVar12) / *(float *)(in_ECX + 0x1c);
      fVar10 = ((float)iVar7 - (float)local_94) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar10);
      FUN_00406030(fVar11);
      FUN_00406030(fVar10);
      FUN_00406030(fVar11);
      FUN_00406030(fVar10);
      FUN_00406030(fVar10);
      FUN_00406030(fVar11);
      FUN_00406030(fVar10);
      FUN_00406030(fVar11);
      FUN_00406030(fVar10);
      iVar7 = FUN_004d4db0();
      fVar9 = (float10)iVar7;
      iVar7 = FUN_004d4da0();
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,fVar12,local_94,(float)fVar9,(float)iVar7);
      iVar7 = FUN_004d4db0();
      iVar8 = FUN_004d4da0();
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,0,local_94,(float)(iVar5 - iVar7),(float)iVar8);
      iVar7 = FUN_004d4da0();
      iVar8 = FUN_004d4db0();
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,fVar12,0,(float)iVar8,(float)(iVar6 - iVar7));
      iVar7 = FUN_004d4db0();
      iVar8 = FUN_004d4da0();
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar12 = (float)(iVar6 - iVar8);
      fVar11 = (float)(iVar5 - iVar7);
      local_94 = 0;
      fVar10 = 0.0;
    }
    else {
      fVar12 = ((float)iVar7 - (float)local_94) / *(float *)(in_ECX + 0x20);
      FUN_00406030(fVar12);
      FUN_00406030(fVar12);
      FUN_00406030(fVar12);
      FUN_00406030(fVar12);
      iVar7 = FUN_004d4da0();
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar11 = (float)iVar5;
      fVar10 = (float)local_ac;
      FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,fVar10,local_94,fVar11,(float)iVar7);
      iVar5 = FUN_004d4da0();
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      fVar12 = (float)(iVar6 - iVar5);
      local_94 = 0;
    }
  }
  else {
    iVar7 = FUN_004d4db0();
    if (iVar5 <= iVar7) {
      uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,(float)local_ac,local_94,(float)iVar5,
                   (float)iVar6);
      return;
    }
    fVar12 = ((float)iVar7 - (float)local_ac) / *(float *)(in_ECX + 0x1c);
    FUN_00406030(fVar12);
    FUN_00406030(fVar12);
    FUN_00406030(fVar12);
    FUN_00406030(fVar12);
    iVar7 = FUN_004d4db0();
    uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar12 = (float)iVar6;
    FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,(float)local_ac,local_94,(float)iVar7,fVar12);
    iVar6 = FUN_004d4db0();
    uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar11 = (float)(iVar5 - iVar6);
    fVar10 = 0.0;
  }
  FUN_00402210(iVar4,uVar3 & 0x100,uVar3 & 0x10,fVar10,local_94,fVar11,fVar12);
  return;
}


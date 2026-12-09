// rea decompile_all
// name: FUN_00450360
// address: 0x450360
// body: available
// range: 0x450360-0x453195 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00450360(void)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ushort uVar7;
  int in_ECX;
  float10 fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  int local_b0;
  int local_8c;
  int local_5c;
  
  FUN_00406380();
  uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
  if ((uVar7 & 0x40) == 0) {
    return;
  }
  fVar11 = *(float *)(in_ECX + 0x24);
  iVar2 = *(int *)(in_ECX + 0x1cc);
  if (*(int *)(in_ECX + 0x1c8) < 500) {
    iVar3 = (*(int *)(in_ECX + 0x1c8) * 9) / 500;
    if (iVar2 == 0) {
      return;
    }
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
      if (fVar11 != 0.0) {
        fVar11 = (fVar11 * 3.1415927) / 180.0;
        FUN_00401740(fVar11);
        FUN_00401760(fVar11);
      }
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      goto LAB_004530eb;
    }
    fVar11 = *(float *)(in_ECX + 0xc);
    fVar10 = *(float *)(in_ECX + 0x14);
    local_b0 = FUN_004d4db0();
    fVar9 = *(float *)(in_ECX + 0x10);
    fVar1 = *(float *)(in_ECX + 0x18);
    local_b0 = (int)ROUND(fVar11 + fVar10) % local_b0;
    iVar3 = FUN_004d4da0();
    local_8c = (int)ROUND(fVar9 + fVar1) % iVar3;
    if (local_b0 < 0) {
      iVar4 = FUN_004d4db0();
      local_b0 = local_b0 + iVar4;
    }
    if (local_8c < 0) {
      local_8c = local_8c + iVar3;
    }
    iVar3 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_b0;
    iVar4 = (int)ROUND(*(float *)(in_ECX + 0x20)) + local_8c;
    iVar5 = FUN_004d4da0();
    if (iVar5 < iVar4) {
      iVar6 = FUN_004d4db0();
      if (iVar6 < iVar3) {
        fVar11 = (float)local_b0;
        fVar10 = ((float)iVar6 - fVar11) / *(float *)(in_ECX + 0x1c);
        fVar9 = ((float)iVar5 - (float)local_8c) / *(float *)(in_ECX + 0x20);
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
        iVar5 = FUN_004d4db0();
        fVar8 = (float10)iVar5;
        iVar5 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar11,local_8c,(float)fVar8,(float)iVar5);
        iVar5 = FUN_004d4db0();
        iVar6 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,0,local_8c,(float)(iVar3 - iVar5),(float)iVar6
                    );
        iVar5 = FUN_004d4da0();
        iVar6 = FUN_004d4db0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar11,0,(float)iVar6,(float)(iVar4 - iVar5));
        iVar5 = FUN_004d4db0();
        iVar6 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar11 = (float)(iVar4 - iVar6);
        fVar10 = (float)(iVar3 - iVar5);
        local_8c = 0;
        fVar9 = 0.0;
      }
      else {
        fVar11 = ((float)iVar5 - (float)local_8c) / *(float *)(in_ECX + 0x20);
        FUN_00406030(fVar11);
        FUN_00406030(fVar11);
        FUN_00406030(fVar11);
        FUN_00406030(fVar11);
        iVar5 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar10 = (float)iVar3;
        fVar9 = (float)local_b0;
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar9,local_8c,fVar10,(float)iVar5);
        iVar3 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar11 = (float)(iVar4 - iVar3);
        local_8c = 0;
      }
      goto LAB_004516ec;
    }
    iVar5 = FUN_004d4db0();
    if (iVar3 <= iVar5) {
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,(float)local_b0,local_8c,(float)iVar3,
                   (float)iVar4);
      return;
    }
    fVar11 = ((float)iVar5 - (float)local_b0) / *(float *)(in_ECX + 0x1c);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    iVar5 = FUN_004d4db0();
    uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar11 = (float)iVar4;
    FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,(float)local_b0,local_8c,(float)iVar5,fVar11);
    iVar4 = FUN_004d4db0();
    iVar3 = iVar3 - iVar4;
  }
  else {
    if (iVar2 == 0) {
      return;
    }
    if ((uVar7 & 0x200) == 0) {
      if (fVar11 != 0.0) {
        fVar11 = (fVar11 * 3.1415927) / 180.0;
        FUN_00401740(fVar11);
        FUN_00401760(fVar11);
      }
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      iVar3 = 8;
LAB_004530eb:
      FUN_004019d0(iVar2,uVar7 & 0x80,uVar7 & 0x100,uVar7 & 0x10,iVar3);
      return;
    }
    fVar11 = *(float *)(in_ECX + 0xc);
    fVar10 = *(float *)(in_ECX + 0x14);
    local_5c = FUN_004d4db0();
    fVar9 = *(float *)(in_ECX + 0x10);
    fVar1 = *(float *)(in_ECX + 0x18);
    local_5c = (int)ROUND(fVar11 + fVar10) % local_5c;
    iVar3 = FUN_004d4da0();
    local_b0 = (int)ROUND(fVar9 + fVar1) % iVar3;
    if (local_5c < 0) {
      iVar4 = FUN_004d4db0();
      local_5c = local_5c + iVar4;
    }
    if (local_b0 < 0) {
      local_b0 = local_b0 + iVar3;
    }
    iVar3 = local_5c + (int)ROUND(*(float *)(in_ECX + 0x1c));
    iVar5 = local_b0 + (int)ROUND(*(float *)(in_ECX + 0x20));
    iVar4 = FUN_004d4da0();
    if (iVar4 < iVar5) {
      iVar6 = FUN_004d4db0();
      if (iVar6 < iVar3) {
        fVar11 = (float)local_5c;
        fVar10 = ((float)iVar6 - fVar11) / *(float *)(in_ECX + 0x1c);
        fVar9 = ((float)iVar4 - (float)local_b0) / *(float *)(in_ECX + 0x20);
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
        iVar4 = FUN_004d4db0();
        fVar8 = (float10)iVar4;
        iVar4 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar11,local_b0,(float)fVar8,(float)iVar4);
        iVar4 = FUN_004d4db0();
        iVar6 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,0,local_b0,(float)(iVar3 - iVar4),(float)iVar6
                    );
        iVar4 = FUN_004d4da0();
        iVar6 = FUN_004d4db0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar11,0,(float)iVar6,(float)(iVar5 - iVar4));
        iVar4 = FUN_004d4db0();
        iVar6 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar11 = (float)(iVar5 - iVar6);
        fVar10 = (float)(iVar3 - iVar4);
        local_8c = 0;
        fVar9 = 0.0;
      }
      else {
        fVar11 = ((float)iVar4 - (float)local_b0) / *(float *)(in_ECX + 0x20);
        FUN_00406030(fVar11);
        FUN_00406030(fVar11);
        FUN_00406030(fVar11);
        FUN_00406030(fVar11);
        iVar4 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar10 = (float)iVar3;
        fVar9 = (float)local_5c;
        FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar9,local_b0,fVar10,(float)iVar4);
        iVar3 = FUN_004d4da0();
        uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar11 = (float)(iVar5 - iVar3);
        local_8c = 0;
      }
      goto LAB_004516ec;
    }
    iVar4 = FUN_004d4db0();
    if (iVar3 <= iVar4) {
      uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,(float)local_5c,local_b0,(float)iVar3,
                   (float)iVar5);
      return;
    }
    fVar11 = ((float)iVar4 - (float)local_5c) / *(float *)(in_ECX + 0x1c);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    FUN_00406030(fVar11);
    iVar4 = FUN_004d4db0();
    uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    fVar11 = (float)iVar5;
    FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,(float)local_5c,local_b0,(float)iVar4,fVar11);
    iVar4 = FUN_004d4db0();
    iVar3 = iVar3 - iVar4;
    local_8c = local_b0;
  }
  fVar10 = (float)iVar3;
  uVar7 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
  fVar9 = 0.0;
LAB_004516ec:
  FUN_00402210(iVar2,uVar7 & 0x100,uVar7 & 0x10,fVar9,local_8c,fVar10,fVar11);
  return;
}


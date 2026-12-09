// rea decompile_all
// name: FUN_004415c0
// address: 0x4415c0
// body: available
// range: 0x4415c0-0x4415e5 inclusive
// range: 0x4415f0-0x442c8a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004415c0(void)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int in_ECX;
  undefined4 *puVar8;
  uint uVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  int local_e0;
  int local_8c;
  undefined4 local_50 [4];
  undefined4 local_40 [4];
  float local_30;
  float local_2c;
  int local_28;
  double local_20;
  int local_14;
  
  if (*(char *)(in_ECX + 0x236) == '\0') {
    FUN_0040e9b0();
  }
  else {
    puVar8 = (undefined4 *)(in_ECX + 0x42);
    uVar9 = 0;
    do {
      uVar2 = *puVar8;
      *(undefined4 *)((int)local_50 + uVar9) = puVar8[-4];
      *(undefined4 *)((int)local_40 + uVar9) = uVar2;
      FUN_004414d0();
      uVar9 = uVar9 + 4;
      puVar8 = puVar8 + 1;
    } while (uVar9 < 0x10);
    local_30 = -*(float *)(in_ECX + 0x1c) * 0.5;
    iVar3 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
    local_14 = *(int *)(in_ECX + 0x28) + 0x1c0;
    local_2c = -*(float *)(in_ECX + 0x20) * 0.5;
    fVar12 = *(float *)(in_ECX + 0x18);
    fVar11 = *(float *)(in_ECX + 0x10);
    fVar10 = *(float *)(in_ECX + 0x20);
    if (iVar3 != 0) {
      fVar4 = *(float *)(in_ECX + 0x1c) * 0.5 + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc)
              + local_30;
      if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
        uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_004019d0(iVar3,uVar1 & 0x80,uVar1 & 0x100,uVar1 & 0x10,*(int *)(in_ECX + 0x1f0) >> 10);
        return;
      }
      local_20 = (double)fVar4;
      local_e0 = FUN_004d4db0();
      fVar12 = fVar12 + fVar11 + fVar10 * 0.5 + local_2c;
      local_e0 = (int)ROUND(fVar4) % local_e0;
      iVar5 = FUN_004d4da0();
      local_8c = (int)ROUND(fVar12) % iVar5;
      if (local_e0 < 0) {
        iVar6 = FUN_004d4db0();
        local_e0 = local_e0 + iVar6;
      }
      if (local_8c < 0) {
        local_8c = local_8c + iVar5;
      }
      iVar6 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_e0;
      iVar5 = (int)ROUND(*(float *)(in_ECX + 0x20)) + local_8c;
      local_28 = iVar5;
      iVar7 = FUN_004d4da0();
      if (iVar7 < iVar5) {
        iVar5 = FUN_004d4db0();
        if (iVar5 < iVar6) {
          fVar12 = (float)local_e0;
          fVar11 = ((float)iVar5 - fVar12) / *(float *)(in_ECX + 0x1c);
          fVar10 = ((float)iVar7 - (float)local_8c) / *(float *)(in_ECX + 0x20);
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
          iVar5 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,fVar12,local_8c,(float)iVar5,(float)iVar7);
          iVar5 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,0,local_8c,(float)(iVar6 - iVar5),
                       (float)iVar7);
          iVar5 = FUN_004d4da0();
          iVar7 = FUN_004d4db0();
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,fVar12,0,(float)iVar7,
                       (float)(local_28 - iVar5));
          iVar5 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar12 = (float)(local_28 - iVar7);
          fVar11 = (float)(iVar6 - iVar5);
          local_8c = 0;
          fVar10 = 0.0;
        }
        else {
          fVar12 = ((float)iVar7 - (float)local_8c) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          iVar5 = FUN_004d4da0();
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar11 = (float)iVar6;
          fVar10 = (float)local_e0;
          FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,fVar10,local_8c,fVar11,(float)iVar5);
          iVar5 = FUN_004d4da0();
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar12 = (float)(local_28 - iVar5);
          local_8c = 0;
        }
      }
      else {
        iVar5 = FUN_004d4db0();
        if (iVar6 <= iVar5) {
          uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,(float)local_e0,local_8c,(float)iVar6,
                       (float)local_28);
          return;
        }
        fVar12 = ((float)iVar5 - (float)local_e0) / *(float *)(in_ECX + 0x1c);
        FUN_00406030(fVar12);
        FUN_00406030(fVar12);
        FUN_00406030(fVar12);
        FUN_00406030(fVar12);
        iVar5 = FUN_004d4db0();
        uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar12 = (float)local_28;
        FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,(float)local_e0,local_8c,(float)iVar5,fVar12);
        iVar5 = FUN_004d4db0();
        uVar1 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        fVar11 = (float)(iVar6 - iVar5);
        fVar10 = 0.0;
      }
      FUN_00402210(iVar3,uVar1 & 0x100,uVar1 & 0x10,fVar10,local_8c,fVar11,fVar12);
      return;
    }
  }
  return;
}


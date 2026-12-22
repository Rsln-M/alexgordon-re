// rea decompile_all
// name: FUN_0045b8b0
// address: 0x45b8b0
// body: available
// range: 0x45b8b0-0x45cf84 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x45cf80 to 0x40e9b0 FUN_0040e9b0 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0045b8b0(void)

{
  float fVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int in_ECX;
  uint uVar8;
  ushort uVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  int local_c0;
  int local_64;
  
  uVar8 = *(uint *)(in_ECX + 0x25c);
  if (uVar8 < *(uint *)(in_ECX + 0x260)) {
    iVar4 = *(int *)(in_ECX + 0x1ec);
    iVar2 = *(int *)(iVar4 + 4);
    if (iVar2 != 0) {
      fVar12 = *(float *)(in_ECX + 0xc);
      fVar11 = *(float *)(in_ECX + 0x14);
      if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
        uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        iVar4 = FUN_004019d0(iVar2,uVar3 & 0x80,uVar3 & 0x100,uVar3 & 0x10,
                             *(int *)(in_ECX + 0x1f0) >> 10);
        return iVar4;
      }
      local_c0 = FUN_004d4db0();
      fVar10 = *(float *)(in_ECX + 0x10);
      fVar1 = *(float *)(in_ECX + 0x18);
      local_c0 = (int)ROUND(fVar12 + fVar11) % local_c0;
      iVar4 = FUN_004d4da0();
      local_64 = (int)ROUND(fVar10 + fVar1) % iVar4;
      if (local_c0 < 0) {
        iVar5 = FUN_004d4db0();
        local_c0 = local_c0 + iVar5;
      }
      if (local_64 < 0) {
        local_64 = local_64 + iVar4;
      }
      iVar4 = (int)ROUND(*(float *)(in_ECX + 0x1c)) + local_c0;
      iVar5 = (int)ROUND(*(float *)(in_ECX + 0x20)) + local_64;
      iVar6 = FUN_004d4da0();
      if (iVar6 < iVar5) {
        iVar7 = FUN_004d4db0();
        if (iVar7 < iVar4) {
          fVar12 = (float)local_c0;
          fVar11 = ((float)iVar7 - fVar12) / *(float *)(in_ECX + 0x1c);
          fVar10 = ((float)iVar6 - (float)local_64) / *(float *)(in_ECX + 0x20);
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
          iVar6 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar2,uVar3 & 0x100,uVar3 & 0x10,fVar12,local_64,(float)iVar6,(float)iVar7);
          iVar6 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar2,uVar3 & 0x100,uVar3 & 0x10,0,local_64,(float)(iVar4 - iVar6),
                       (float)iVar7);
          iVar6 = FUN_004d4da0();
          iVar7 = FUN_004d4db0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(iVar2,uVar3 & 0x100,uVar3 & 0x10,fVar12,0,(float)iVar7,(float)(iVar5 - iVar6)
                      );
          iVar6 = FUN_004d4db0();
          iVar7 = FUN_004d4da0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          uVar9 = uVar3 & 0x10;
          fVar12 = (float)(iVar5 - iVar7);
          fVar11 = (float)(iVar4 - iVar6);
          local_64 = 0;
          fVar10 = 0.0;
          uVar3 = uVar3 & 0x100;
        }
        else {
          fVar12 = ((float)iVar6 - (float)local_64) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          iVar6 = FUN_004d4da0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar11 = (float)iVar4;
          fVar10 = (float)local_c0;
          FUN_00402210(iVar2,uVar3 & 0x100,uVar3 & 0x10,fVar10,local_64,fVar11,(float)iVar6);
          iVar4 = FUN_004d4da0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          uVar9 = uVar3 & 0x10;
          uVar3 = uVar3 & 0x100;
          fVar12 = (float)(iVar5 - iVar4);
          local_64 = 0;
        }
      }
      else {
        iVar6 = FUN_004d4db0();
        if (iVar6 < iVar4) {
          fVar12 = ((float)iVar6 - (float)local_c0) / *(float *)(in_ECX + 0x1c);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          FUN_00406030(fVar12);
          iVar6 = FUN_004d4db0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar12 = (float)iVar5;
          FUN_00402210(iVar2,uVar3 & 0x100,uVar3 & 0x10,(float)local_c0,local_64,(float)iVar6,fVar12
                      );
          iVar5 = FUN_004d4db0();
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          uVar9 = uVar3 & 0x10;
          fVar11 = (float)(iVar4 - iVar5);
          fVar10 = 0.0;
          uVar3 = uVar3 & 0x100;
        }
        else {
          uVar3 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          uVar9 = uVar3 & 0x10;
          fVar12 = (float)iVar5;
          fVar11 = (float)iVar4;
          fVar10 = (float)local_c0;
          uVar3 = uVar3 & 0x100;
        }
      }
      iVar4 = FUN_00402210(iVar2,uVar3,uVar9,fVar10,local_64,fVar11,fVar12);
    }
  }
  else {
    iVar4 = *(int *)(in_ECX + 0x264);
    if (((iVar4 == 0) || (uVar8 <= iVar4 - 100U)) ||
       (uVar8 = (uVar8 - iVar4) + 100, iVar4 = uVar8 * -0x33333333, (uVar8 / 10 & 1) != 0)) {
      iVar4 = FUN_0040e9b0();
      return iVar4;
    }
  }
  return iVar4;
}


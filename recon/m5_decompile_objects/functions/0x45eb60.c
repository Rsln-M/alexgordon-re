// rea decompile_all
// name: FUN_0045eb60
// address: 0x45eb60
// body: available
// range: 0x45eb60-0x46032d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0045eb60(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  ushort uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int in_ECX;
  int iVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  int local_cc;
  int local_68;
  
  if (*(int *)(in_ECX + 0x22c) == 1) {
    if (*(uint *)(in_ECX + 0x228) < 0x3e9) {
      iVar11 = 1000 - *(uint *)(in_ECX + 0x228);
      fVar14 = (float)iVar11;
      if (iVar11 < 0) {
        fVar14 = fVar14 + 4.2949673e+09;
      }
      fVar14 = (fVar14 * (*(float *)(in_ECX + 0x1cc) - *(float *)(in_ECX + 0x23c))) / 1000.0;
    }
    else {
      fVar14 = 0.0;
    }
    fVar13 = *(float *)(in_ECX + 0x1c0);
    fVar12 = *(float *)(in_ECX + 0xc);
    fVar1 = *(float *)(in_ECX + 0x1c8);
    iVar11 = *(int *)(*(int *)(in_ECX + 0x200) + 4);
    fVar2 = *(float *)(in_ECX + 0x1c4);
    fVar3 = *(float *)(in_ECX + 0x10);
    if (iVar11 != 0) {
      fVar4 = *(float *)(in_ECX + 0x230);
      if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) != 0) {
        local_cc = FUN_004d4db0();
        fVar5 = *(float *)(in_ECX + 0x234);
        local_cc = (int)ROUND(fVar4 + fVar1 * 0.5 + fVar13 + fVar12) % local_cc;
        iVar7 = FUN_004d4da0();
        local_68 = (int)ROUND(fVar5 + fVar2 + fVar3 + fVar14) % iVar7;
        if (local_cc < 0) {
          iVar8 = FUN_004d4db0();
          local_cc = local_cc + iVar8;
        }
        if (local_68 < 0) {
          local_68 = local_68 + iVar7;
        }
        iVar7 = (int)ROUND(*(float *)(in_ECX + 0x238)) + local_cc;
        iVar8 = (int)ROUND(*(float *)(in_ECX + 0x23c)) + local_68;
        iVar9 = FUN_004d4da0();
        if (iVar9 < iVar8) {
          iVar10 = FUN_004d4db0();
          if (iVar10 < iVar7) {
            fVar14 = (float)local_cc;
            fVar13 = ((float)iVar10 - fVar14) / *(float *)(in_ECX + 0x238);
            fVar12 = ((float)iVar9 - (float)local_68) / *(float *)(in_ECX + 0x23c);
            FUN_00406030(fVar12);
            FUN_00406030(fVar13);
            FUN_00406030(fVar12);
            FUN_00406030(fVar13);
            FUN_00406030(fVar12);
            FUN_00406030(fVar12);
            FUN_00406030(fVar13);
            FUN_00406030(fVar12);
            FUN_00406030(fVar13);
            FUN_00406030(fVar12);
            iVar9 = FUN_004d4db0();
            iVar10 = FUN_004d4da0();
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,fVar14,local_68,(float)iVar9,
                         (float)iVar10);
            iVar9 = FUN_004d4db0();
            iVar10 = FUN_004d4da0();
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,0,local_68,(float)(iVar7 - iVar9),
                         (float)iVar10);
            iVar9 = FUN_004d4da0();
            iVar10 = FUN_004d4db0();
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,fVar14,0,(float)iVar10,
                         (float)(iVar8 - iVar9));
            iVar9 = FUN_004d4db0();
            iVar10 = FUN_004d4da0();
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            fVar14 = (float)(iVar8 - iVar10);
            fVar13 = (float)(iVar7 - iVar9);
            local_68 = 0;
            fVar12 = 0.0;
          }
          else {
            fVar14 = ((float)iVar9 - (float)local_68) / *(float *)(in_ECX + 0x23c);
            FUN_00406030(fVar14);
            FUN_00406030(fVar14);
            FUN_00406030(fVar14);
            FUN_00406030(fVar14);
            iVar9 = FUN_004d4da0();
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            fVar13 = (float)iVar7;
            fVar12 = (float)local_cc;
            FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,fVar12,local_68,fVar13,(float)iVar9);
            iVar7 = FUN_004d4da0();
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            fVar14 = (float)(iVar8 - iVar7);
            local_68 = 0;
          }
        }
        else {
          iVar9 = FUN_004d4db0();
          if (iVar7 <= iVar9) {
            uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,(float)local_cc,local_68,(float)iVar7,
                         (float)iVar8);
            FUN_00406380();
            return;
          }
          fVar14 = ((float)iVar9 - (float)local_cc) / *(float *)(in_ECX + 0x238);
          FUN_00406030(fVar14);
          FUN_00406030(fVar14);
          FUN_00406030(fVar14);
          FUN_00406030(fVar14);
          iVar9 = FUN_004d4db0();
          uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar14 = (float)iVar8;
          FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,(float)local_cc,local_68,(float)iVar9,
                       fVar14);
          iVar8 = FUN_004d4db0();
          uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          fVar13 = (float)(iVar7 - iVar8);
          fVar12 = 0.0;
        }
        FUN_00402210(iVar11,uVar6 & 0x100,uVar6 & 0x10,fVar12,local_68,fVar13,fVar14);
        FUN_00406380();
        return;
      }
      uVar6 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_004019d0(iVar11,uVar6 & 0x80,uVar6 & 0x100,uVar6 & 0x10,*(int *)(in_ECX + 0x204) >> 10);
    }
  }
  FUN_00406380();
  return;
}


// rea decompile_all
// name: FUN_0042b670
// address: 0x42b670
// body: available
// range: 0x42b670-0x42b9ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0042b670(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  int iVar10;
  undefined2 extraout_var;
  undefined4 uVar11;
  uint uVar12;
  int iVar13;
  int unaff_ESI;
  float10 fVar14;
  float local_30;
  
  *(float *)(unaff_ESI + 0x10) = *(float *)(unaff_ESI + 0x10) * 0.9;
  fVar6 = *(float *)(unaff_ESI + 0x34) * 0.03141593;
  fVar14 = (float10)FUN_005def00();
  fVar7 = (((float)fVar14 * 0.5 + 0.5) * 0.3 + 0.7) * *(float *)(unaff_ESI + 0x34) * 1.1;
  fVar14 = (float10)FUN_005deb4a();
  *(float *)(unaff_ESI + 0x24) = (float)fVar14;
  pfVar5 = *(float **)(*(int *)(unaff_ESI + 0x38) + 0x10);
  fVar1 = *pfVar5;
  fVar2 = *(float *)(unaff_ESI + 0x14);
  fVar3 = pfVar5[1];
  fVar4 = *(float *)(unaff_ESI + 0x18);
  FUN_005deb8a(*(undefined4 *)(unaff_ESI + 0xc));
  fVar14 = (float10)FUN_005deb4a();
  fVar14 = (float10)FUN_0041f890((float)fVar14);
  local_30 = (float)fVar14;
  DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
  if ((uint)((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 100) >> 0xf) < 8) {
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    local_30 = (float)(DAT_00628aec >> 0x10) * 3.1415927 * 3.0517578e-05 + local_30;
  }
  if (local_30 <= fVar6) {
    if (local_30 < -fVar6) {
      local_30 = -fVar6;
    }
  }
  else {
    local_30 = fVar6;
  }
  uVar12 = 0;
  if (**(int **)(unaff_ESI + 0x38) != 0) {
    iVar13 = 0;
    do {
      iVar10 = *(int *)(*(int *)(unaff_ESI + 0x38) + 4) + iVar13;
      if (iVar10 != unaff_ESI) {
        fVar6 = *(float *)(iVar10 + 0x14) - *(float *)(unaff_ESI + 0x14);
        fVar8 = *(float *)(iVar10 + 0x18) - *(float *)(unaff_ESI + 0x18);
        fVar9 = fVar6 * fVar6 + fVar8 * fVar8;
        if ((fVar9 < *(float *)(unaff_ESI + 8) * *(float *)(unaff_ESI + 8)) && (0.0 < fVar9)) {
          if (fVar6 * -*(float *)(unaff_ESI + 0x20) + *(float *)(unaff_ESI + 0x1c) * fVar8 <= 0.0) {
            *(float *)(unaff_ESI + 0x10) = *(float *)(unaff_ESI + 0x10) + 0.003141593;
          }
          else {
            *(float *)(unaff_ESI + 0x10) = *(float *)(unaff_ESI + 0x10) - 0.003141593;
          }
        }
      }
      uVar12 = uVar12 + 1;
      iVar13 = iVar13 + 0x3c;
    } while (uVar12 < **(uint **)(unaff_ESI + 0x38));
  }
  *(float *)(unaff_ESI + 0x10) = local_30 * 0.1 + *(float *)(unaff_ESI + 0x10);
  fVar14 = (float10)FUN_005deb4a();
  *(float *)(unaff_ESI + 0xc) = (float)fVar14;
  fVar14 = (float10)FUN_005def00();
  *(float *)(unaff_ESI + 0x1c) = (float)fVar14 * fVar7;
  fVar14 = (float10)FUN_005dedd0();
  *(float *)(unaff_ESI + 0x20) = (float)fVar14 * fVar7;
  *(float *)(unaff_ESI + 0x14) = *(float *)(unaff_ESI + 0x14) + *(float *)(unaff_ESI + 0x1c);
  *(float *)(unaff_ESI + 0x18) = *(float *)(unaff_ESI + 0x20) + *(float *)(unaff_ESI + 0x18);
  fVar2 = ABS(fVar1 - fVar2);
  fVar1 = *(float *)(unaff_ESI + 8);
  uVar11 = CONCAT22(extraout_var,
                    (ushort)(fVar1 < fVar2) << 8 | (ushort)(NAN(fVar1) || NAN(fVar2)) << 10 |
                    (ushort)(fVar1 == fVar2) << 0xe);
  if (fVar1 >= fVar2 && (fVar1 == fVar2) == 0) {
    fVar2 = ABS(fVar3 - fVar4);
    fVar1 = *(float *)(unaff_ESI + 8);
    uVar11 = CONCAT22(extraout_var,
                      (ushort)(fVar1 < fVar2) << 8 | (ushort)(NAN(fVar1) || NAN(fVar2)) << 10 |
                      (ushort)(fVar1 == fVar2) << 0xe);
    if (fVar1 >= fVar2 && (fVar1 == fVar2) == 0) {
      return CONCAT31((int3)((uint)uVar11 >> 8),1);
    }
  }
  return uVar11;
}


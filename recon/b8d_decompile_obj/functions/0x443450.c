// rea decompile_all
// name: FUN_00443450
// address: 0x443450
// body: available
// range: 0x443450-0x443662 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00443450(void)

{
  float fVar1;
  ushort uVar2;
  int iVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  undefined2 uVar8;
  uint uVar9;
  int unaff_ESI;
  float10 fVar10;
  
  iVar3 = *(int *)(unaff_ESI + 0x284);
  fVar4 = *(float *)(iVar3 + 0x170) * *(float *)(unaff_ESI + 0x1d4);
  uVar9 = (int)*(short *)(unaff_ESI + 0x22a) >> 0x1f;
  *(float *)(unaff_ESI + 0x1d4) = fVar4;
  iVar7 = ((int)*(short *)(unaff_ESI + 0x22a) ^ uVar9) - uVar9;
  fVar6 = (float)iVar7;
  fVar1 = *(float *)(unaff_ESI + 0x1dc) - fVar6;
  uVar8 = (undefined2)((uint)iVar7 >> 0x10);
  if (fVar1 <= *(float *)(unaff_ESI + 0x10)) {
    fVar5 = *(float *)(unaff_ESI + 0x1dc) + fVar6;
    fVar1 = *(float *)(unaff_ESI + 0x10);
    uVar9 = CONCAT22(uVar8,(ushort)(fVar1 < fVar5) << 8 | (ushort)(NAN(fVar1) || NAN(fVar5)) << 10 |
                           (ushort)(fVar1 == fVar5) << 0xe);
    if (fVar1 < fVar5 || (fVar1 == fVar5) != 0) {
      if ((*(char *)(unaff_ESI + 0x236) == '\0') && (*(char *)(unaff_ESI + 0x237) == '\0')) {
        if (*(char *)(unaff_ESI + 0x26d) != '\0') {
          if (fVar6 <= 0.0) {
            *(undefined4 *)(unaff_ESI + 0x270) = 0;
            *(undefined1 *)(unaff_ESI + 0x26d) = 0;
          }
          else {
            fVar10 = (float10)FUN_005dea30();
            *(int *)(unaff_ESI + 0x270) =
                 (int)ROUND(((float)*(ushort *)(unaff_ESI + 0x250) * (float)fVar10) / 3.1415927);
            *(undefined1 *)(unaff_ESI + 0x26d) = 0;
          }
        }
        uVar2 = *(ushort *)(unaff_ESI + 0x250);
        if (uVar2 == 0) {
          return 0;
        }
        iVar3 = *(int *)(unaff_ESI + 0x270);
        fVar4 = (float)iVar3;
        if (iVar3 < 0) {
          fVar4 = fVar4 + 4.2949673e+09;
        }
        fVar10 = (float10)FUN_00401760((fVar4 * 3.1415927) / (float)uVar2);
        uVar9 = (uint)uVar2 * 2;
        *(float *)(unaff_ESI + 0x1d4) =
             (float)(fVar10 * (float10)iVar7 + (float10)*(float *)(unaff_ESI + 0x1dc)) -
             *(float *)(unaff_ESI + 0x10);
        *(uint *)(unaff_ESI + 0x270) = (iVar3 + 10U) % uVar9;
        return (iVar3 + 10U) / uVar9;
      }
    }
    else {
      fVar4 = *(float *)(unaff_ESI + 0x10) + fVar4;
      uVar9 = CONCAT22(uVar8,(ushort)(fVar5 < fVar4) << 8 | (ushort)(NAN(fVar5) || NAN(fVar4)) << 10
                             | (ushort)(fVar5 == fVar4) << 0xe);
      if (fVar5 < fVar4) {
        uVar9 = FUN_0041fa00(-*(float *)(iVar3 + 0x15c),*(undefined4 *)(iVar3 + 0x164));
        *(undefined1 *)(unaff_ESI + 0x26d) = 1;
        return uVar9;
      }
    }
  }
  else {
    fVar4 = *(float *)(unaff_ESI + 0x10) + fVar4;
    uVar9 = CONCAT22(uVar8,(ushort)(fVar1 < fVar4) << 8 | (ushort)(NAN(fVar1) || NAN(fVar4)) << 10 |
                           (ushort)(fVar1 == fVar4) << 0xe);
    if (fVar1 >= fVar4 && (fVar1 == fVar4) == 0) {
      uVar9 = FUN_0041fa00(*(undefined4 *)(iVar3 + 0x15c),*(undefined4 *)(iVar3 + 0x164));
      *(undefined1 *)(unaff_ESI + 0x26d) = 1;
      return uVar9;
    }
  }
  *(undefined1 *)(unaff_ESI + 0x26d) = 1;
  return uVar9;
}


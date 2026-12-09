// rea decompile_all
// name: FUN_0042be50
// address: 0x42be50
// body: available
// range: 0x42be50-0x42c054 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0042be50(void)

{
  int *piVar1;
  float fVar2;
  int iVar3;
  float fVar4;
  int unaff_ESI;
  float10 fVar5;
  
  piVar1 = (int *)(unaff_ESI + 0x38);
  *piVar1 = *piVar1 + 10;
  if (-1 < *piVar1) {
    FUN_00401450();
    iVar3 = *(int *)(unaff_ESI + 0x3c) * 0x1c;
    if ((0 < *(int *)(&DAT_00628acc + *(int *)(unaff_ESI + 0x3c) * 0x1c)) &&
       (*(int *)(unaff_ESI + 0x38) < *(int *)(&DAT_00628acc + *(int *)(unaff_ESI + 0x3c) * 0x1c))) {
      FUN_005de620();
    }
    fVar2 = *(float *)(unaff_ESI + 0x24) - *(float *)(unaff_ESI + 0x1c);
    fVar4 = *(float *)(unaff_ESI + 0x28) - *(float *)(unaff_ESI + 0x20);
    fVar5 = (float10)FUN_00403e30(fVar2 * fVar2 + fVar4 * fVar4);
    if (fVar5 - (float10)*(float *)(unaff_ESI + 0x80) < (float10)1.0) {
      return 0;
    }
    FUN_005deb8a(*(undefined4 *)(unaff_ESI + 0x7c));
    fVar5 = (float10)FUN_005deb4a();
    FUN_0041f890((float)fVar5);
    fVar5 = (float10)FUN_005deb4a();
    *(float *)(unaff_ESI + 0x7c) = (float)fVar5;
    if (*(float *)(&DAT_00628abc + iVar3) <= *(float *)(unaff_ESI + 0x80)) {
      fVar2 = *(float *)(&DAT_00628abc + iVar3);
    }
    else {
      fVar2 = *(float *)(&DAT_00628ab8 + iVar3) + *(float *)(unaff_ESI + 0x80);
    }
    *(float *)(unaff_ESI + 0x80) = fVar2;
    fVar5 = (float10)FUN_005def00();
    *(float *)(unaff_ESI + 0x1c) =
         (float)fVar5 * *(float *)(unaff_ESI + 0x80) + *(float *)(unaff_ESI + 0x1c);
    fVar5 = (float10)FUN_005dedd0();
    *(float *)(unaff_ESI + 0x20) =
         (float)fVar5 * *(float *)(unaff_ESI + 0x80) + *(float *)(unaff_ESI + 0x20);
  }
  return 1;
}


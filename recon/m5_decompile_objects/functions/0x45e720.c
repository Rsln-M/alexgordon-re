// rea decompile_all
// name: FUN_0045e720
// address: 0x45e720
// body: available
// range: 0x45e720-0x45e872 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e720(float param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int unaff_ESI;
  float10 fVar4;
  
  param_1 = *(float *)(unaff_ESI + 0x38) + param_1;
  if (0.0 <= param_1) {
    if (*(float *)(unaff_ESI + 0x30) < param_1) {
      param_1 = *(float *)(unaff_ESI + 0x30);
    }
  }
  else {
    param_1 = 0.0;
  }
  fVar4 = (float10)FUN_005dec60((double)param_1);
  *(float *)(unaff_ESI + 0x34) = (float)fVar4;
  iVar2 = (int)ROUND((float)fVar4);
  *(float *)(unaff_ESI + 0x34) = param_1 - *(float *)(unaff_ESI + 0x34);
  if (*(int *)(unaff_ESI + 0x40) != iVar2) {
    *(int *)(unaff_ESI + 0x40) = iVar2;
    iVar2 = iVar2 + -1;
    if (iVar2 < 0) {
      puVar3 = *(undefined4 **)(unaff_ESI + 4);
    }
    else if (iVar2 < *(int *)(unaff_ESI + 0x44)) {
      puVar3 = (undefined4 *)(*(int *)(unaff_ESI + 4) + iVar2 * 8);
    }
    else {
      puVar3 = (undefined4 *)(*(int *)(unaff_ESI + 4) + -8 + *(int *)(unaff_ESI + 0x44) * 8);
    }
    *(undefined4 *)(unaff_ESI + 0x10) = *puVar3;
    *(undefined4 *)(unaff_ESI + 0x14) = puVar3[1];
    iVar2 = *(int *)(unaff_ESI + 0x40);
    if (iVar2 < 0) {
      puVar3 = *(undefined4 **)(unaff_ESI + 4);
    }
    else if (iVar2 < *(int *)(unaff_ESI + 0x44)) {
      puVar3 = (undefined4 *)(*(int *)(unaff_ESI + 4) + iVar2 * 8);
    }
    else {
      puVar3 = (undefined4 *)(*(int *)(unaff_ESI + 4) + -8 + *(int *)(unaff_ESI + 0x44) * 8);
    }
    *(undefined4 *)(unaff_ESI + 0x18) = *puVar3;
    *(undefined4 *)(unaff_ESI + 0x1c) = puVar3[1];
    iVar2 = *(int *)(unaff_ESI + 0x40) + 1;
    if (iVar2 < 0) {
      puVar3 = *(undefined4 **)(unaff_ESI + 4);
    }
    else if (iVar2 < *(int *)(unaff_ESI + 0x44)) {
      puVar3 = (undefined4 *)(*(int *)(unaff_ESI + 4) + iVar2 * 8);
    }
    else {
      puVar3 = (undefined4 *)(*(int *)(unaff_ESI + 4) + -8 + *(int *)(unaff_ESI + 0x44) * 8);
    }
    *(undefined4 *)(unaff_ESI + 0x20) = *puVar3;
    *(undefined4 *)(unaff_ESI + 0x24) = puVar3[1];
    iVar2 = *(int *)(unaff_ESI + 0x40) + 2;
    if (-1 < iVar2) {
      iVar1 = *(int *)(unaff_ESI + 0x44);
      if (iVar2 < iVar1) {
        *(undefined4 *)(unaff_ESI + 0x28) = *(undefined4 *)(*(int *)(unaff_ESI + 4) + iVar2 * 8);
        *(undefined4 *)(unaff_ESI + 0x2c) = *(undefined4 *)(*(int *)(unaff_ESI + 4) + iVar2 * 8 + 4)
        ;
        return;
      }
      *(undefined4 *)(unaff_ESI + 0x28) = *(undefined4 *)(*(int *)(unaff_ESI + 4) + -8 + iVar1 * 8);
      *(undefined4 *)(unaff_ESI + 0x2c) = *(undefined4 *)(*(int *)(unaff_ESI + 4) + iVar1 * 8 + -4);
      return;
    }
    *(undefined4 *)(unaff_ESI + 0x28) = **(undefined4 **)(unaff_ESI + 4);
    *(undefined4 *)(unaff_ESI + 0x2c) = (*(undefined4 **)(unaff_ESI + 4))[1];
  }
  return;
}


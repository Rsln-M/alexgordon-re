// rea decompile_all
// name: FUN_00438370
// address: 0x438370
// body: available
// range: 0x438370-0x43851b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00438370(void)

{
  int iVar1;
  float fVar2;
  float *in_ECX;
  int unaff_ESI;
  
  iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
  if (-(float)(*(int *)(iVar1 + 0x80) / 2 - *(int *)(iVar1 + 0x100) / 2) <= *in_ECX) {
    iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
    if ((float)(*(int *)(iVar1 + 0x80) / 2 - *(int *)(iVar1 + 0x100) / 2) < *in_ECX) {
      iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
      fVar2 = (float)(*(int *)(iVar1 + 0x80) / 2 - *(int *)(iVar1 + 0x100) / 2);
      goto LAB_0043842f;
    }
  }
  else {
    iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
    fVar2 = -(float)(*(int *)(iVar1 + 0x80) / 2 - *(int *)(iVar1 + 0x100) / 2);
LAB_0043842f:
    *in_ECX = fVar2;
  }
  iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
  if (-(float)(*(int *)(iVar1 + 0x84) / 2 - *(int *)(iVar1 + 0x104) / 2) <= in_ECX[1]) {
    iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
    if (in_ECX[1] <= (float)(*(int *)(iVar1 + 0x84) / 2 - *(int *)(iVar1 + 0x104) / 2))
    goto LAB_004384f2;
    iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
    fVar2 = (float)(*(int *)(iVar1 + 0x84) / 2 - *(int *)(iVar1 + 0x104) / 2);
  }
  else {
    iVar1 = *(int *)(*(int *)(unaff_ESI + 0x2c) + 8);
    fVar2 = -(float)(*(int *)(iVar1 + 0x84) / 2 - *(int *)(iVar1 + 0x104) / 2);
  }
  in_ECX[1] = fVar2;
LAB_004384f2:
  if (((*(byte *)(*(int *)(*(int *)(unaff_ESI + 0x2c) + 8) + 0x178) & 8) != 0) &&
     (-80.0 < in_ECX[1])) {
    in_ECX[1] = -80.0;
    return;
  }
  return;
}


// rea decompile_all
// name: FUN_0045e8a0
// address: 0x45e8a0
// body: available
// range: 0x45e8a0-0x45e96f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e8a0(void)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  int unaff_EDI;
  float10 fVar4;
  float local_1c;
  float local_10;
  float local_c;
  
  iVar2 = *(int *)(unaff_EDI + 0xc);
  fVar1 = (float)iVar2;
  *(undefined4 *)(unaff_EDI + 0x40) = 0xffffffff;
  if (iVar2 < 0) {
    fVar1 = fVar1 + 4.2949673e+09;
  }
  *(int *)(unaff_EDI + 0x44) = iVar2;
  *(float *)(unaff_EDI + 0x30) = fVar1;
  *(undefined4 *)(unaff_EDI + 0x34) = 0;
  *(undefined4 *)(unaff_EDI + 0x38) = 0;
  if (iVar2 == 0) {
    return;
  }
  pfVar3 = *(float **)(unaff_EDI + 4);
  local_1c = 0.0;
  local_10 = pfVar3[iVar2 * 2 + -2];
  local_c = pfVar3[iVar2 * 2 + -1];
  do {
    fVar4 = (float10)FUN_00403e30((pfVar3[1] - local_c) * (pfVar3[1] - local_c) +
                                  (*pfVar3 - local_10) * (*pfVar3 - local_10));
    iVar2 = iVar2 + -1;
    local_1c = (float)(fVar4 + (float10)local_1c);
    local_10 = *pfVar3;
    local_c = pfVar3[1];
    pfVar3 = pfVar3 + 2;
  } while (iVar2 != 0);
  *(float *)(unaff_EDI + 0x3c) = fVar1 / local_1c;
  return;
}


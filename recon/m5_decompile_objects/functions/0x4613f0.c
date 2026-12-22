// rea decompile_all
// name: FUN_004613f0
// address: 0x4613f0
// body: available
// range: 0x4613f0-0x4614aa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004613f0(void)

{
  float fVar1;
  float *in_EAX;
  float *unaff_EBX;
  int unaff_ESI;
  float *unaff_EDI;
  float10 fVar2;
  
  *unaff_EDI = *in_EAX - (*(float *)(unaff_ESI + 0x14) + *(float *)(unaff_ESI + 0xc) +
                         (*(float *)(unaff_ESI + 0x200) + *(float *)(unaff_ESI + 0x1f8)) * 0.5);
  fVar1 = in_EAX[1] -
          (*(float *)(unaff_ESI + 0x18) + *(float *)(unaff_ESI + 0x10) +
          (*(float *)(unaff_ESI + 0x204) + *(float *)(unaff_ESI + 0x1fc)) * 0.5);
  unaff_EDI[1] = fVar1;
  fVar2 = (float10)FUN_00403e30(*unaff_EDI * *unaff_EDI + fVar1 * fVar1);
  if (*(float *)(unaff_ESI + 500) < (float)fVar2) {
    fVar1 = *(float *)(unaff_ESI + 500) / (float)fVar2;
    *unaff_EDI = fVar1 * *unaff_EDI;
    unaff_EDI[1] = fVar1 * unaff_EDI[1];
    *unaff_EDI = *unaff_EBX + *unaff_EDI;
    unaff_EDI[1] = unaff_EBX[1] + unaff_EDI[1];
    return;
  }
  *unaff_EDI = *unaff_EBX + *unaff_EDI;
  unaff_EDI[1] = unaff_EBX[1] + unaff_EDI[1];
  return;
}


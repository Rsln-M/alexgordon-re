// rea decompile_all
// name: FUN_0043a8e0
// address: 0x43a8e0
// body: available
// range: 0x43a8e0-0x43a9f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043a8e0(void)

{
  float *pfVar1;
  float *pfVar2;
  int unaff_ESI;
  int unaff_EDI;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_10;
  int local_c;
  int local_8;
  
  if (*(float *)(unaff_EDI + 4) <= 0.0) {
    local_20 = 0.0;
    pfVar1 = &local_20;
    pfVar2 = &local_28;
    local_1c = *(float *)(unaff_EDI + 4) - *(float *)(unaff_ESI + 0x1cc);
    local_28 = *(float *)(unaff_ESI + 0x1c8) +
               *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
    local_24 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
               *(float *)(unaff_ESI + 0x1cc);
  }
  else {
    local_28 = 0.0;
    pfVar1 = &local_28;
    pfVar2 = &local_20;
    local_24 = *(float *)(unaff_ESI + 0x1cc) + *(float *)(unaff_EDI + 4);
    local_20 = *(float *)(unaff_ESI + 0x1c8) +
               *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
    local_1c = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10);
  }
  FUN_0043b5b0(pfVar2,pfVar1);
  if ((local_c != 0) || (local_8 != 0)) {
    if (0.0 < *(float *)(unaff_EDI + 4)) {
      *(float *)(unaff_ESI + 0x10) =
           ((*(float *)(unaff_ESI + 0x1cc) + *(float *)(unaff_EDI + 4)) * local_10 +
           *(float *)(unaff_ESI + 0x10)) - *(float *)(unaff_ESI + 0x1cc);
      return;
    }
    *(float *)(unaff_ESI + 0x10) =
         *(float *)(unaff_ESI + 0x10) + *(float *)(unaff_ESI + 0x1cc) +
         (*(float *)(unaff_EDI + 4) - *(float *)(unaff_ESI + 0x1cc)) * local_10;
  }
  return;
}


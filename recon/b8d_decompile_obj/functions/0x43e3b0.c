// rea decompile_all
// name: FUN_0043e3b0
// address: 0x43e3b0
// body: available
// range: 0x43e3b0-0x43e474 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043e3b0(void)

{
  float fVar1;
  int iVar2;
  int unaff_ESI;
  float *unaff_EDI;
  
  if ((*(float *)(unaff_ESI + 0x294) == -1.0) && (*(float *)(unaff_ESI + 0x298) == -1.0)) {
    iVar2 = FUN_004d4db0();
    *(float *)(unaff_ESI + 0x294) = (float)iVar2;
    iVar2 = FUN_004d4da0();
    *(float *)(unaff_ESI + 0x298) = (float)iVar2;
  }
  fVar1 = *unaff_EDI * *(float *)(unaff_ESI + 0x294);
  *(float *)(unaff_ESI + 0x1c) = fVar1;
  *(float *)(unaff_ESI + 0x1c8) = fVar1;
  fVar1 = *(float *)(unaff_ESI + 0x298) * unaff_EDI[1];
  *(float *)(unaff_ESI + 0x20) = fVar1;
  *(float *)(unaff_ESI + 0x1cc) = fVar1;
  fVar1 = *(float *)(unaff_ESI + 0x29c) * *unaff_EDI - *(float *)(unaff_ESI + 0x1c8) * 0.5;
  *(float *)(unaff_ESI + 0x14) = fVar1;
  *(float *)(unaff_ESI + 0x1c0) = fVar1;
  fVar1 = *(float *)(unaff_ESI + 0x2a0) * *unaff_EDI - *(float *)(unaff_ESI + 0x1cc) * 0.5;
  *(float *)(unaff_ESI + 0x18) = fVar1;
  *(float *)(unaff_ESI + 0x1c4) = fVar1;
  return;
}


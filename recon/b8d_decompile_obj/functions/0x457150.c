// rea decompile_all
// name: FUN_00457150
// address: 0x457150
// body: available
// range: 0x457150-0x4571d0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00457150(undefined4 param_1)

{
  int unaff_EBX;
  float *unaff_ESI;
  float *unaff_EDI;
  float10 fVar1;
  
  fVar1 = (float10)FUN_00401740(param_1);
  *unaff_ESI = (float)(fVar1 * (float10)32.0 * (float10)*unaff_EDI);
  fVar1 = (float10)FUN_00401760(param_1);
  unaff_ESI[1] = (float)(fVar1 * (float10)32.0 * (float10)unaff_EDI[1]);
  unaff_ESI[6] = unaff_ESI[6] + 0.003141593;
  *(char *)((int)unaff_ESI + 0x12) = (char)((uint)*(byte *)((int)unaff_ESI + 0x16) * unaff_EBX >> 8)
  ;
  *(char *)((int)unaff_ESI + 0x11) = (char)((uint)*(byte *)((int)unaff_ESI + 0x15) * unaff_EBX >> 8)
  ;
  *(char *)(unaff_ESI + 4) = (char)((uint)*(byte *)(unaff_ESI + 5) * unaff_EBX >> 8);
  *(undefined1 *)((int)unaff_ESI + 0x13) = 0xff;
  unaff_ESI[2] = *unaff_EDI * 64.0;
  unaff_ESI[3] = unaff_EDI[1] * 64.0;
  return;
}


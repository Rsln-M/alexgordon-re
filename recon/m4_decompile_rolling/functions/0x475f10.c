// rea decompile_all
// name: FUN_00475f10
// address: 0x475f10
// body: available
// range: 0x475f10-0x476028 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00475f10(void)

{
  int *in_ECX;
  code *pcVar1;
  int *unaff_ESI;
  float local_14;
  float fStack_10;
  float fStack_c;
  
  (**(code **)(*in_ECX + 0x70))();
  fStack_10 = (float)unaff_ESI[0x70] + (float)unaff_ESI[3] + (float)unaff_ESI[0x72] * 0.5;
  fStack_c = (float)unaff_ESI[0x71] + (float)unaff_ESI[4] + (float)unaff_ESI[0x73] * 0.5;
  local_14 = local_14 - fStack_c;
  if (-1.0 <= (float)&local_14 - fStack_10) {
    if ((float)&local_14 - fStack_10 <= 1.0) {
      return;
    }
    *(undefined1 *)(unaff_ESI + 0x8c) = 1;
    unaff_ESI[0x91] = 300;
    unaff_ESI[0x8f] = -0x41b33333;
    unaff_ESI[0x90] = 0;
    pcVar1 = *(code **)(*unaff_ESI + 0x70);
  }
  else {
    *(undefined1 *)(unaff_ESI + 0x8c) = 1;
    unaff_ESI[0x91] = 300;
    unaff_ESI[0x8f] = 0x3e4ccccd;
    unaff_ESI[0x90] = 0;
    pcVar1 = *(code **)(*unaff_ESI + 0x70);
  }
  (*pcVar1)(&fStack_10);
  local_14 = local_14 - *(float *)(unaff_ESI[0x1c] + 0x118);
  fStack_10 = fStack_10 - *(float *)(unaff_ESI[0x1c] + 0x11c);
  FUN_00496cd0(0x3f800000);
  return;
}


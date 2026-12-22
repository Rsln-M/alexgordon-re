// rea decompile_all
// name: FUN_00476030
// address: 0x476030
// body: available
// range: 0x476030-0x4760b9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00476030(void)

{
  float *in_EAX;
  int in_ECX;
  int *unaff_ESI;
  float local_c [3];
  
  *(undefined1 *)(unaff_ESI + 0x8c) = 1;
  unaff_ESI[0x91] = in_ECX;
  if (in_ECX == 0) {
    unaff_ESI[0x74] = (int)((float)unaff_ESI[0x74] + *in_EAX);
    unaff_ESI[0x75] = (int)(in_EAX[1] + (float)unaff_ESI[0x75]);
  }
  else {
    unaff_ESI[0x8f] = (int)*in_EAX;
    unaff_ESI[0x90] = (int)in_EAX[1];
  }
  (**(code **)(*unaff_ESI + 0x70))(local_c);
  local_c[0] = local_c[0] - *(float *)(unaff_ESI[0x1c] + 0x11c);
  FUN_00496cd0(0x3f800000);
  return;
}


// rea decompile_all
// name: FUN_0044a290
// address: 0x44a290
// body: available
// range: 0x44a290-0x44a2dd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a290(int param_1)

{
  int in_ECX;
  
  if ((*(int *)(in_ECX + 0x2c8) != 0) && (*(int *)(in_ECX + 0x2c8) == param_1)) {
    *(undefined4 *)(in_ECX + 0x2c8) = 0;
  }
  if (*(int *)(in_ECX + 0x2cc) == param_1) {
    *(undefined4 *)(in_ECX + 0x2cc) = 0;
    if (0 < *(int *)(in_ECX + 0x29c)) {
      FUN_004498a0();
      return;
    }
    *(undefined4 *)(in_ECX + 0x288) = 6;
  }
  return;
}


// rea decompile_all
// name: FUN_00449920
// address: 0x449920
// body: available
// range: 0x449920-0x4499d1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4499be to 0x4498a0 FUN_004498a0 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00449920(void)

{
  ushort *puVar1;
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x288) == 2) {
    if (*(int *)(in_ECX + 0x2cc) != 0) {
      FUN_0043e3b0();
    }
    if (*(int *)(in_ECX + 0x2c8) != 0) {
      FUN_0043e3b0();
    }
    *(undefined4 *)(in_ECX + 0x288) = 3;
    *(undefined4 *)(in_ECX + 0x28c) = 0;
  }
  if (((3 < *(int *)(in_ECX + 0x288)) && (*(int *)(in_ECX + 0x2cc) != 0)) &&
     (*(int *)(in_ECX + 0x288) < 5)) {
    puVar1 = (ushort *)(*(int *)(in_ECX + 0x2cc) + 0x30);
    *puVar1 = *puVar1 & 0xfffe;
    *(undefined4 *)(in_ECX + 0x2cc) = 0;
    if (0 < *(int *)(in_ECX + 0x29c)) {
      FUN_004498a0();
      return;
    }
    *(undefined4 *)(in_ECX + 0x288) = 6;
  }
  return;
}


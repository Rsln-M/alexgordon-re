// rea decompile_all
// name: FUN_0049ad30
// address: 0x49ad30
// body: available
// range: 0x49ad30-0x49ad58 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049ad30(void)

{
  int iVar1;
  int in_ECX;
  
  if (*(char *)(in_ECX + 0x54) != '\0') {
    if (*(int *)(in_ECX + 0xf8) != 0) {
      FUN_00432280();
      return;
    }
    FUN_00403990(in_ECX + 0xdc,0,0xffffffff);
    iVar1 = FUN_0048db00();
    if (iVar1 != 0) {
      iVar1 = FUN_005c4c78();
      if (iVar1 != 0) {
        *(int *)(in_ECX + 0xf8) = iVar1 + 0xdc;
      }
    }
    *(undefined4 *)(in_ECX + 0x234) = *(undefined4 *)(in_ECX + 0xf8);
  }
  return;
}


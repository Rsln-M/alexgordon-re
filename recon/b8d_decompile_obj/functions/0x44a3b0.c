// rea decompile_all
// name: FUN_0044a3b0
// address: 0x44a3b0
// body: available
// range: 0x44a3b0-0x44a422 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a3b0(void)

{
  undefined4 *in_EAX;
  
  FUN_00440360();
  *in_EAX = cWarrior::vftable;
  in_EAX[0x9a] = 0;
  in_EAX[0x9b] = 0xf;
  *(undefined1 *)(in_EAX + 0x96) = 0;
  in_EAX[0x9c] = 0;
  in_EAX[0x9d] = 0;
  in_EAX[0xa4] = 0;
  in_EAX[0xa5] = 0xf;
  *(undefined1 *)(in_EAX + 0xa0) = 0;
  in_EAX[0xa6] = 0;
  in_EAX[0xa7] = 0;
  in_EAX[0xaa] = 0;
  in_EAX[0xa9] = 0;
  *(undefined1 *)(in_EAX + 0x93) = 0;
  in_EAX[0xb5] = 0;
  in_EAX[0xab] = 0;
  return;
}


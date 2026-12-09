// rea decompile_all
// name: FUN_004531a0
// address: 0x4531a0
// body: available
// range: 0x4531a0-0x453226 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004531a0(void)

{
  undefined4 *in_EAX;
  undefined2 local_10;
  undefined2 local_e;
  
  FUN_00428ec0();
  in_EAX[0x74] = 0;
  in_EAX[0x75] = 0;
  *(undefined2 *)(in_EAX + 0x1b) = 0;
  *(undefined2 *)(in_EAX + 0x78) = 0;
  *(undefined2 *)((int)in_EAX + 0x1e2) = 0;
  *in_EAX = cFallSurface::vftable;
  *(undefined1 *)(in_EAX + 0x7b) = 0;
  *(undefined1 *)((int)in_EAX + 0x1ed) = 0;
  in_EAX[0x7c] = 0;
  *(undefined1 *)((int)in_EAX + 0x1ee) = 0;
  FUN_004563a0();
  *(undefined2 *)(in_EAX + 0x79) = local_10;
  *(undefined2 *)((int)in_EAX + 0x1e6) = local_e;
  in_EAX[0x7a] = 0;
  return;
}


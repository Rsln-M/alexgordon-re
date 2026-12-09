// rea decompile_all
// name: FUN_00448ff0
// address: 0x448ff0
// body: available
// range: 0x448ff0-0x4490e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00448ff0(void)

{
  undefined4 *in_EAX;
  
  FUN_00428ec0();
  in_EAX[0x74] = 0;
  in_EAX[0x75] = 0;
  *(undefined2 *)(in_EAX + 0x78) = 0;
  *(undefined2 *)((int)in_EAX + 0x1e2) = 0;
  *in_EAX = cTrap::vftable;
  *(undefined2 *)(in_EAX + 0xa4) = 0;
  *(undefined2 *)((int)in_EAX + 0x292) = 0;
  *(undefined2 *)(in_EAX + 0xa5) = 0;
  *(undefined2 *)((int)in_EAX + 0x296) = 0;
  *(undefined2 *)(in_EAX + 0x1b) = 0;
  *(undefined1 *)(in_EAX + 0xa6) = 0;
  *(undefined1 *)((int)in_EAX + 0x299) = 0;
  *(undefined1 *)((int)in_EAX + 0x29a) = 0;
  *(undefined1 *)((int)in_EAX + 0x29b) = 0;
  in_EAX[0xa8] = 0xffffffff;
  in_EAX[0xa7] = 0xffffffff;
  in_EAX[0xa9] = 2000;
  in_EAX[0xaa] = 0xffffffff;
  in_EAX[0xaf] = 0xffffffff;
  *(undefined2 *)(in_EAX + 0xab) = 0;
  *(undefined2 *)((int)in_EAX + 0x2ae) = 0;
  *(undefined2 *)(in_EAX + 0xad) = 0;
  *(undefined2 *)((int)in_EAX + 0x2b6) = 0;
  *(undefined2 *)(in_EAX + 0xae) = 0;
  in_EAX[0xa3] = 0;
  *(undefined2 *)(in_EAX + 0xb0) = 0;
  in_EAX[0xb1] = 0;
  *(undefined2 *)((int)in_EAX + 0x2b2) = 0;
  *(undefined2 *)(in_EAX + 0xac) = 0;
  *(undefined1 *)(in_EAX + 0xa1) = 0;
  *(undefined1 *)(in_EAX + 0x79) = 0;
  *(undefined1 *)(in_EAX + 0x81) = 0;
  *(undefined1 *)(in_EAX + 0x89) = 0;
  *(undefined1 *)(in_EAX + 0x91) = 0;
  *(undefined1 *)(in_EAX + 0x99) = 0;
  return;
}


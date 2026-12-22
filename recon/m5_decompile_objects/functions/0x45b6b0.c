// rea decompile_all
// name: FUN_0045b6b0
// address: 0x45b6b0
// body: available
// range: 0x45b6b0-0x45b77f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045b6b0(void)

{
  undefined4 *unaff_ESI;
  
  FUN_0040e740();
  unaff_ESI[0x87] = 0;
  *unaff_ESI = cDynamicCoin::vftable;
  unaff_ESI[0x8b] = 0;
  *(undefined2 *)((int)unaff_ESI + 0x232) = 0;
  *(undefined2 *)(unaff_ESI + 0x8c) = 0;
  *(undefined2 *)((int)unaff_ESI + 0x236) = 0;
  *(undefined2 *)(unaff_ESI + 0x8d) = 0;
  *(undefined2 *)((int)unaff_ESI + 0x23a) = 0;
  *(undefined2 *)(unaff_ESI + 0x8e) = 0;
  *(undefined2 *)((int)unaff_ESI + 0x23e) = 0;
  *(undefined2 *)(unaff_ESI + 0x8f) = 0;
  *(undefined2 *)((int)unaff_ESI + 0x22a) = 0;
  *(undefined2 *)(unaff_ESI + 0x8a) = 0;
  unaff_ESI[0x88] = 0x3f800000;
  unaff_ESI[0x89] = 0x3f000000;
  *(undefined1 *)(unaff_ESI + 0x91) = 0;
  unaff_ESI[0x93] = 0;
  *(undefined2 *)(unaff_ESI + 0x1b) = 8;
  *(undefined2 *)(unaff_ESI + 0x86) = 0x62;
  *(undefined2 *)((int)unaff_ESI + 0x21a) = 0x62;
  *(undefined1 *)(unaff_ESI + 0x94) = 1;
  unaff_ESI[0x95] = 0;
  unaff_ESI[0x96] = 0x3e99999a;
  unaff_ESI[0x98] = 0;
  *(undefined1 *)(unaff_ESI + 0x9a) = 0;
  unaff_ESI[0x99] = 1000;
  return;
}


// rea decompile_all
// name: FUN_0043e1b0
// address: 0x43e1b0
// body: available
// range: 0x43e1b0-0x43e2d4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043e1b0(void)

{
  undefined4 *unaff_ESI;
  
  FUN_0040e740();
  unaff_ESI[0x87] = 0;
  unaff_ESI[0x89] = 0;
  *unaff_ESI = cBullet::vftable;
  unaff_ESI[0x9c] = 0;
  unaff_ESI[0x9b] = 0;
  *(undefined2 *)(unaff_ESI + 0xad) = 0;
  *(undefined1 *)(unaff_ESI + 0xbb) = 0;
  unaff_ESI[0xe6] = 0;
  unaff_ESI[0x88] = 0x3f800000;
  unaff_ESI[0x8a] = 0x3f400000;
  unaff_ESI[0x8b] = 0;
  unaff_ESI[0x8c] = 0x40000000;
  unaff_ESI[0x8d] = 0x3f800000;
  unaff_ESI[0x8e] = 0x3f800000;
  unaff_ESI[0x8f] = 0x3f000000;
  unaff_ESI[0x90] = 0x3f000000;
  unaff_ESI[0x9e] = 0;
  unaff_ESI[0x9f] = 0;
  unaff_ESI[0x92] = 0;
  *(undefined1 *)((int)unaff_ESI + 0x276) = 0;
  unaff_ESI[0x91] = 0;
  unaff_ESI[0xab] = 0;
  *(undefined2 *)(unaff_ESI + 0x1b) = 0x80;
  *(undefined2 *)(unaff_ESI + 0x86) = 0x66;
  *(undefined2 *)((int)unaff_ESI + 0x21a) = 0x62;
  unaff_ESI[0xa2] = 0;
  unaff_ESI[0xa3] = 0;
  unaff_ESI[0xa1] = 0;
  unaff_ESI[0xa4] = 0xbf800000;
  unaff_ESI[0xa5] = 0xbf800000;
  unaff_ESI[0xa6] = 0xbf800000;
  unaff_ESI[0xa9] = 0;
  unaff_ESI[0xaa] = 0;
  *(undefined1 *)(unaff_ESI + 0x93) = 0;
  unaff_ESI[0xa0] = 0;
  *(undefined1 *)((int)unaff_ESI + 0x2b1) = 0;
  *(undefined1 *)(unaff_ESI + 0xac) = 0;
  *(undefined1 *)((int)unaff_ESI + 0x2b2) = 0;
  unaff_ESI[0xa7] = 0;
  unaff_ESI[0xa8] = 0;
  return;
}


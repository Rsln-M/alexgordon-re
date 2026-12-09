// rea decompile_all
// name: FUN_00432d50
// address: 0x432d50
// body: available
// range: 0x432d50-0x432ded inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432d50(void)

{
  undefined4 *unaff_ESI;
  
  unaff_ESI[0x15] = DAT_0062f214;
  DAT_0062f214 = DAT_0062f214 + 1;
  *(undefined2 *)(unaff_ESI + 0x1b) = 0;
  *unaff_ESI = cDynamic::vftable;
  FUN_0040cb40(200);
  *(undefined1 *)(unaff_ESI + 0x70) = 0;
  *unaff_ESI = cSkewTile::vftable;
  unaff_ESI[0x71] = 0;
  unaff_ESI[0x72] = 0;
  *(undefined2 *)(unaff_ESI + 0x73) = 0;
  *(undefined2 *)((int)unaff_ESI + 0x1ce) = 0;
  unaff_ESI[0x74] = 0;
  unaff_ESI[0x75] = 0;
  unaff_ESI[0x76] = 0;
  unaff_ESI[0x77] = 0;
  unaff_ESI[0x78] = 0;
  unaff_ESI[0x79] = 0;
  unaff_ESI[0x7a] = 0;
  unaff_ESI[0x7b] = 0;
  unaff_ESI[0x7f] = 0;
  unaff_ESI[0x7c] = 0;
  unaff_ESI[0x7d] = 0;
  unaff_ESI[0x7e] = 0;
  return;
}


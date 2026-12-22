// rea decompile_all
// name: FUN_0045e970
// address: 0x45e970
// body: available
// range: 0x45e970-0x45e9c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e970(void)

{
  uint uVar1;
  uint *unaff_ESI;
  uint unaff_EDI;
  
  unaff_ESI[3] = 0;
  if (((void *)unaff_ESI[1] != (void *)0x0) && ((char)unaff_ESI[2] != '\0')) {
    _free((void *)unaff_ESI[1]);
  }
  *unaff_ESI = 0;
  unaff_ESI[1] = 0;
  unaff_ESI[3] = 0;
  if (unaff_EDI == 0) {
    unaff_ESI[1] = 0;
    *unaff_ESI = 0;
    *(undefined1 *)(unaff_ESI + 2) = 1;
    return;
  }
  *unaff_ESI = unaff_EDI;
  uVar1 = thunk_FUN_005c324a(-(uint)((int)((ulonglong)unaff_EDI * 8 >> 0x20) != 0) |
                             (uint)((ulonglong)unaff_EDI * 8));
  unaff_ESI[1] = uVar1;
  *(undefined1 *)(unaff_ESI + 2) = 1;
  return;
}


// rea decompile_all
// name: FUN_0045d650
// address: 0x45d650
// body: available
// range: 0x45d650-0x45d6d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d650(char param_1)

{
  int in_EAX;
  int unaff_EDI;
  
  *(undefined1 *)(in_EAX + 0x23f) = 0;
  *(undefined1 *)(in_EAX + 0x240) = 0;
  if ((((param_1 == '\0') && (unaff_EDI != *(int *)(in_EAX + 0x244))) && (unaff_EDI == 1)) &&
     (((*(short *)(in_EAX + 0x20e) != 0 || (*(short *)(in_EAX + 0x210) != 0)) &&
      ((*(short *)(in_EAX + 0x1e8) == 0 && (*(short *)(in_EAX + 0x1ea) == 0)))))) {
    if (*(char *)(in_EAX + 0x1f0) != '\0') {
      FUN_004086f0("PLATE_START",0x3f800000);
      *(undefined4 *)(in_EAX + 0x244) = 1;
      return;
    }
    FUN_004086f0("PLATE_FINISH",0x3f800000);
  }
  *(int *)(in_EAX + 0x244) = unaff_EDI;
  return;
}


// rea decompile_all
// name: FUN_0045d6e0
// address: 0x45d6e0
// body: available
// range: 0x45d6e0-0x45d7e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d6e0(void)

{
  int extraout_ECX;
  
  FUN_00408030();
  *(undefined4 *)(extraout_ECX + 0x1d8) = *(undefined4 *)(extraout_ECX + 0xc);
  *(undefined4 *)(extraout_ECX + 0x1dc) = *(undefined4 *)(extraout_ECX + 0x10);
  *(int *)(extraout_ECX + 0x204) = (*(int *)(extraout_ECX + 0x204) * 100) / 1000;
  *(undefined2 *)(extraout_ECX + 0x6c) = 2;
  if (*(short *)(extraout_ECX + 0x20c) == 0) {
    *(undefined2 *)(extraout_ECX + 0x20c) = 100;
  }
  *(undefined4 *)(extraout_ECX + 0x21c) = *(undefined4 *)(extraout_ECX + 0x1c0);
  *(undefined4 *)(extraout_ECX + 0x220) = *(undefined4 *)(extraout_ECX + 0x1c4);
  *(undefined4 *)(extraout_ECX + 0x224) = *(undefined4 *)(extraout_ECX + 0x1c8);
  *(undefined4 *)(extraout_ECX + 0x228) = *(undefined4 *)(extraout_ECX + 0x1cc);
  *(undefined4 *)(extraout_ECX + 0x22c) = *(undefined4 *)(extraout_ECX + 0x14);
  *(undefined4 *)(extraout_ECX + 0x230) = *(undefined4 *)(extraout_ECX + 0x18);
  *(undefined4 *)(extraout_ECX + 0x234) = *(undefined4 *)(extraout_ECX + 0x1c);
  *(undefined4 *)(extraout_ECX + 0x238) = *(undefined4 *)(extraout_ECX + 0x20);
  *(undefined1 *)(extraout_ECX + 0x23c) = *(undefined1 *)(*(int *)(extraout_ECX + 0x2c) + 0x142);
  if (*(char *)(extraout_ECX + 0x1f8) == '\0') {
    if ((*(int *)(extraout_ECX + 0x1fc) < 1) && (*(int *)(extraout_ECX + 500) == 0)) {
      *(undefined4 *)(extraout_ECX + 0x244) = 1;
    }
    else {
      *(undefined4 *)(extraout_ECX + 0x244) = 2;
    }
  }
  else {
    *(undefined4 *)(extraout_ECX + 0x244) = 0;
  }
  *(undefined1 *)(extraout_ECX + 0x23f) = 0;
  *(undefined1 *)(extraout_ECX + 0x240) = 0;
  FUN_0045d7f0(extraout_ECX);
  return;
}


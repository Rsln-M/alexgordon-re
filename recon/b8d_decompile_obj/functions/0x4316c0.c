// rea decompile_all
// name: FUN_004316c0
// address: 0x4316c0
// body: available
// range: 0x4316c0-0x431705 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004316c0(void)

{
  int in_EAX;
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  *(undefined4 *)(in_EAX + 0x1c) = 0;
  *(undefined4 *)(in_EAX + 0x20) = 0;
  if (0 < *(int *)(in_EAX + 0xc)) {
    iVar2 = 0;
    do {
      *(undefined1 *)(*(int *)(in_EAX + 0x10) + 0x38 + iVar2) = 0;
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0x108;
    } while (iVar1 < *(int *)(in_EAX + 0xc));
  }
  iVar1 = 0;
  if (0 < *(int *)(in_EAX + 4)) {
    iVar2 = 0;
    do {
      *(undefined2 *)(iVar2 + *(int *)(in_EAX + 8)) = 0;
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0x38;
    } while (iVar1 < *(int *)(in_EAX + 4));
  }
  return;
}


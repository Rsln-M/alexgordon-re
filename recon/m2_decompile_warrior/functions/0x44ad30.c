// rea decompile_all
// name: FUN_0044ad30
// address: 0x44ad30
// body: available
// range: 0x44ad30-0x44aeb0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044ad30(void)

{
  int in_EAX;
  int iVar1;
  float afStack_20 [3];
  float local_14;
  undefined1 auStack_10 [16];
  
  if ((*(int *)(*(int *)(*(int *)(in_EAX + 0x70) + 0x170) + 0x5c) != 0) &&
     (iVar1 = FUN_004410c0(*(undefined4 *)(*(int *)(in_EAX + 0x2d8) + 0x284),0), iVar1 != 0)) {
    (**(code **)(**(int **)(*(int *)(*(int *)(in_EAX + 0x70) + 0x170) + 0x5c) + 0x60))(&local_14);
    (**(code **)(**(int **)(*(int *)(*(int *)(in_EAX + 0x70) + 0x170) + 0x5c) + 0x68))
              (afStack_20,auStack_10);
    (**(code **)(**(int **)(*(int *)(*(int *)(in_EAX + 0x70) + 0x170) + 0x5c) + 0x94))
              (-*(float *)(*(int *)(in_EAX + 0x2d8) + 0x280));
  }
  return;
}


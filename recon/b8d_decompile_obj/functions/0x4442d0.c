// rea decompile_all
// name: FUN_004442d0
// address: 0x4442d0
// body: available
// range: 0x4442d0-0x444340 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_004442d0(void)

{
  int *piVar1;
  uint in_EAX;
  int in_ECX;
  
  if (*(int *)(in_ECX + 600) == 7) {
    return in_EAX & 0xffffff00;
  }
  piVar1 = (int *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x13f4);
  *piVar1 = *piVar1 + 1;
  FUN_004086f0(*(int *)(in_ECX + 0x284) + 0xd0,0x3f800000);
  *(undefined4 *)(in_ECX + 600) = 7;
  FUN_004403d0();
  *(undefined4 *)(in_ECX + 0x1d4) = 0x40a00000;
  *(undefined2 *)(in_ECX + 0x6c) = 0;
  *(undefined2 *)(in_ECX + 0x218) = 0;
  *(undefined2 *)(in_ECX + 0x21a) = 0;
  return 1;
}


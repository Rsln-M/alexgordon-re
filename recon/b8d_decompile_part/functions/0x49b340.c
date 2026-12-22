// rea decompile_all
// name: FUN_0049b340
// address: 0x49b340
// body: available
// range: 0x49b340-0x49b419 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049b340(void)

{
  int in_ECX;
  undefined4 local_28;
  undefined4 local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  *(undefined4 *)(in_ECX + 0xdc) = 0;
  *(undefined4 *)(in_ECX + 0xe0) = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = (float)*(int *)(in_ECX + 0x28);
  local_1c = (float)*(int *)(in_ECX + 0x2c);
  local_10 = 5;
  local_18 = (float)*(int *)(in_ECX + 0x20);
  local_c = 5;
  local_14 = (float)*(int *)(in_ECX + 0x24);
  FUN_0049e240(*(undefined4 *)(in_ECX + 0x60),&local_18,&local_20,&local_28);
  local_10 = 0;
  local_c = 0;
  local_18 = (float)-*(int *)(in_ECX + 0x28);
  local_14 = (float)-*(int *)(in_ECX + 0x2c);
  local_20 = (float)*(int *)(in_ECX + 0x20);
  local_1c = (float)*(int *)(in_ECX + 0x24);
  local_28 = 5;
  local_24 = 5;
  FUN_0049e240(*(undefined4 *)(in_ECX + 0x60),&local_20,&local_18,&local_10);
  return;
}


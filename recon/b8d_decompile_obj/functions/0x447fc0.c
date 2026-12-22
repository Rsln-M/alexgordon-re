// rea decompile_all
// name: FUN_00447fc0
// address: 0x447fc0
// body: available
// range: 0x447fc0-0x44806d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00447fc0(float *param_1,float *param_2)

{
  int in_ECX;
  uint uVar1;
  
  *param_1 = *(float *)(in_ECX + 0x1d8);
  param_1[1] = *(float *)(in_ECX + 0x1dc);
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  uVar1 = (int)*(short *)(in_ECX + 0x218) >> 0x1f;
  *param_1 = *param_1 - (float)(int)(((int)*(short *)(in_ECX + 0x218) ^ uVar1) - uVar1);
  uVar1 = (int)*(short *)(in_ECX + 0x21a) >> 0x1f;
  param_1[1] = param_1[1] - (float)(int)(((int)*(short *)(in_ECX + 0x21a) ^ uVar1) - uVar1);
  uVar1 = (int)*(short *)(in_ECX + 0x218) >> 0x1f;
  *param_2 = (float)(int)(((int)*(short *)(in_ECX + 0x218) ^ uVar1) - uVar1) + *param_2;
  uVar1 = (int)*(short *)(in_ECX + 0x21a) >> 0x1f;
  param_2[1] = (float)(int)(((int)*(short *)(in_ECX + 0x21a) ^ uVar1) - uVar1) + param_2[1];
  *param_1 = *(float *)(in_ECX + 0x58) + *param_1;
  param_1[1] = *(float *)(in_ECX + 0x5c) + param_1[1];
  *param_2 = *(float *)(in_ECX + 0x60) + *param_2;
  param_2[1] = *(float *)(in_ECX + 100) + param_2[1];
  return;
}


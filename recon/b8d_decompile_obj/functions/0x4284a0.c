// rea decompile_all
// name: FUN_004284a0
// address: 0x4284a0
// body: available
// range: 0x4284a0-0x428538 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004284a0(float param_1,float param_2,float param_3)

{
  float fVar1;
  float *in_EAX;
  float *in_ECX;
  float in_EDX;
  
  in_EAX[4] = *in_ECX;
  in_EAX[5] = in_ECX[1];
  in_EAX[6] = 0.0;
  in_EAX[7] = param_2;
  *in_EAX = -param_1 * 0.5;
  in_EAX[1] = 0.0;
  in_EAX[2] = param_1 * 0.5;
  in_EAX[3] = 0.0;
  in_EAX[8] = *in_ECX + -param_1 * 0.5;
  in_EAX[9] = in_ECX[1];
  in_EAX[10] = *in_ECX + param_1 * 0.5;
  fVar1 = in_ECX[1];
  in_EAX[0xc] = param_3;
  in_EAX[0xd] = in_EDX;
  in_EAX[0xb] = fVar1 + param_2;
  in_EAX[0xe] = param_2;
  in_EAX[0x13] = -NAN;
  in_EAX[0x14] = -NAN;
  in_EAX[0x15] = -NAN;
  in_EAX[0x16] = -NAN;
  in_EAX[0xf] = 0.0;
  in_EAX[0x10] = 0.0;
  in_EAX[0x11] = 0.0;
  in_EAX[0x12] = 0.0;
  return;
}


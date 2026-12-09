// rea decompile_all
// name: FUN_004409d0
// address: 0x4409d0
// body: available
// range: 0x4409d0-0x440ba3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004409d0(float *param_1,float *param_2)

{
  float *pfVar1;
  int in_ECX;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  pfVar1 = param_2;
  if (*(short *)(in_ECX + 0x228) < 1) {
    *param_2 = *(float *)(in_ECX + 0x1d8);
    *param_1 = (float)(int)*(short *)(in_ECX + 0x228) + *(float *)(in_ECX + 0x1d8);
  }
  else {
    *param_1 = *(float *)(in_ECX + 0x1d8);
    *param_2 = (float)(int)*(short *)(in_ECX + 0x228) + *(float *)(in_ECX + 0x1d8);
  }
  if (*(short *)(in_ECX + 0x22a) < 1) {
    param_2[1] = *(float *)(in_ECX + 0x1dc);
    param_1[1] = (float)(int)*(short *)(in_ECX + 0x22a) + *(float *)(in_ECX + 0x1dc);
  }
  else {
    param_1[1] = *(float *)(in_ECX + 0x1dc);
    param_2[1] = (float)(int)*(short *)(in_ECX + 0x22a) + *(float *)(in_ECX + 0x1dc);
  }
  *param_1 = *(float *)(in_ECX + 0x14) + *param_1;
  param_1[1] = *(float *)(in_ECX + 0x18) + param_1[1];
  *param_2 = *(float *)(in_ECX + 0x14) + *param_2;
  param_2[1] = *(float *)(in_ECX + 0x18) + param_2[1];
  *param_2 = *(float *)(in_ECX + 0x1c) + *param_2;
  param_2[1] = *(float *)(in_ECX + 0x20) + param_2[1];
  FUN_00429200(&local_10,&local_8);
  if (*param_1 <= local_10) {
    param_2 = (float *)*param_1;
  }
  else {
    param_2 = (float *)local_10;
  }
  *param_1 = (float)param_2;
  if (local_10 <= *pfVar1) {
    local_10 = *pfVar1;
  }
  *pfVar1 = local_10;
  if (*param_1 <= local_8) {
    param_2 = (float *)*param_1;
  }
  else {
    param_2 = (float *)local_8;
  }
  *param_1 = (float)param_2;
  if (local_8 <= *pfVar1) {
    local_8 = *pfVar1;
  }
  *pfVar1 = local_8;
  if (param_1[1] <= local_c) {
    param_2 = (float *)param_1[1];
  }
  else {
    param_2 = (float *)local_c;
  }
  param_1[1] = (float)param_2;
  if (local_c <= pfVar1[1]) {
    local_c = pfVar1[1];
  }
  pfVar1[1] = local_c;
  if (param_1[1] <= local_4) {
    param_2 = (float *)param_1[1];
  }
  else {
    param_2 = (float *)local_4;
  }
  param_1[1] = (float)param_2;
  if (local_4 <= pfVar1[1]) {
    local_4 = pfVar1[1];
  }
  pfVar1[1] = local_4;
  return;
}


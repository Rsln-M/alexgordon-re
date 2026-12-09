// rea decompile_all
// name: FUN_00442d20
// address: 0x442d20
// body: available
// range: 0x442d20-0x442ee9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00442d20(char *param_1,undefined4 param_2)

{
  char cVar1;
  char *pcVar2;
  int in_ECX;
  undefined4 local_8;
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(param_1,(int)pcVar2 - (int)(param_1 + 1));
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0.0;
  }
  *(float *)(in_ECX + 0x20) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0.0;
  }
  *(float *)(in_ECX + 0x24) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0.0;
  }
  local_8 = (undefined4)(longlong)ROUND(_DAT_0066589c);
  *(undefined4 *)(in_ECX + 0x28) = local_8;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0.0;
  }
  *(float *)(in_ECX + 0x2c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0.0;
  }
  *(float *)(in_ECX + 0x30) = _DAT_0066589c;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x34) = _DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x38) = _DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x3c) = _DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
    *(undefined4 *)(in_ECX + 0x40) = 0;
    return;
  }
  *(undefined4 *)(in_ECX + 0x40) = _DAT_00665898;
  return;
}


// rea decompile_all
// name: FUN_0043e300
// address: 0x43e300
// body: available
// range: 0x43e300-0x43e375 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043e300(undefined4 *param_1)

{
  undefined4 local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005e3d28;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  local_4 = 0;
  if ((*(int *)(DAT_0062f224 + 0x4b4) != 0) && ((int *)param_1[0x9c] != (int *)0x0)) {
    (**(code **)(*(int *)param_1[0x9c] + 4))(DAT_006245e0 ^ (int)register0x00000010 - 0x10U);
    param_1[0x9c] = 0;
  }
  param_1[0x1d] = cProto::vftable;
  *param_1 = cInstance::vftable;
  ExceptionList = local_c;
  return;
}


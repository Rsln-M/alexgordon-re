// rea decompile_all
// name: FUN_0047eba0
// address: 0x47eba0
// body: available
// range: 0x47eba0-0x47ec4a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047eba0(undefined4 *param_1)

{
  void *_Memory;
  uint uVar1;
  void *unaff_EBX;
  undefined1 auStackY_a8 [128];
  void *local_c;
  undefined1 *puStack_8;
  uint local_4;
  
  puStack_8 = &LAB_005e2d8d;
  local_c = ExceptionList;
  uVar1 = DAT_006245e0 ^ (uint)(auStackY_a8 + 0x8c);
  ExceptionList = &local_c;
  *param_1 = cContext::vftable;
  local_4 = 1;
  FUN_00411010(uVar1);
  _Memory = (void *)param_1[2];
  if (_Memory != (void *)0x0) {
    FUN_00410df0(_Memory);
    _free(_Memory);
    param_1[2] = 0;
  }
  local_4 = local_4 & 0xffffff00;
  FUN_0047ec60(param_1 + 0x507);
  param_1[0x26] = 0;
  if (((void *)param_1[0x24] != (void *)0x0) && (*(char *)(param_1 + 0x25) != '\0')) {
    _free((void *)param_1[0x24]);
  }
  param_1[0x23] = 0;
  param_1[0x24] = 0;
  ExceptionList = unaff_EBX;
  return;
}


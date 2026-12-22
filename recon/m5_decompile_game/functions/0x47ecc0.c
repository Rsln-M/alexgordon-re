// rea decompile_all
// name: FUN_0047ecc0
// address: 0x47ecc0
// body: available
// range: 0x47ecc0-0x47ed9a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_0047ecc0(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined2 *puVar3;
  undefined1 auStackY_a8 [128];
  int local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_005e2d4e;
  local_c = ExceptionList;
  uVar1 = DAT_006245e0 ^ (uint)(auStackY_a8 + 0x88);
  ExceptionList = &local_c;
  *param_1 = cContext::vftable;
  param_1[0x16] = 0x1e9ef;
  param_1[0x26] = 0;
  param_1[0x24] = 0;
  param_1[0x23] = 0;
  *(undefined1 *)(param_1 + 0x25) = 1;
  local_4 = 0;
  local_10 = 0x12;
  puVar3 = (undefined2 *)((int)param_1 + 0x12a);
  do {
    *(undefined4 *)(puVar3 + -3) = 0;
    *puVar3 = 0;
    puVar3[-1] = 0;
    puVar3[2] = 0;
    puVar3[1] = 0;
    puVar3[4] = 0;
    puVar3[3] = 0;
    puVar3[6] = 0;
    puVar3[5] = 0;
    puVar3[-4] = 0;
    puVar3[-5] = 0;
    FUN_00401000(0x30);
    puVar3 = puVar3 + 0x82;
    local_10 = local_10 + -1;
  } while (-1 < local_10);
  uVar2 = FUN_0047ee10(uVar1);
  param_1[0x508] = uVar2;
  param_1[0x509] = 0;
  param_1[2] = 0;
  ExceptionList = local_c;
  return param_1;
}


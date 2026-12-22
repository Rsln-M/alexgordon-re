// rea decompile_all
// name: FUN_0047ee30
// address: 0x47ee30
// body: available
// range: 0x47ee30-0x47eefc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047ee30(void)

{
  uint uVar1;
  void *unaff_EBX;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 uStack_1c;
  uint uStack_18;
  undefined4 local_14;
  undefined4 local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e3ba8;
  local_c = ExceptionList;
  uVar1 = DAT_006245e0 ^ (int)register0x00000010 - 0x2cU;
  ExceptionList = &local_c;
  local_10 = 0xf;
  local_14 = 0;
  local_24 = 0;
  FUN_00403ad0("data/music/menu.ogg",0x13);
  local_4 = 0;
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))(0,&local_28,uVar1);
  local_c = (void *)0xffffffff;
  if (0xf < uStack_18) {
    _free(unaff_EBX);
  }
  uStack_18 = 0xf;
  uStack_1c = 0;
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 0x2c))(0,0,0x3f747ae147ae147b,0);
  DAT_0062f228 = 0;
  DAT_0062f22c = 0;
  ExceptionList = local_28;
  return;
}


// rea decompile_all
// name: FUN_0047d110
// address: 0x47d110
// body: available
// range: 0x47d110-0x47d656 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047d110(void)

{
  int in_ECX;
  void *local_4c;
  uint local_38;
  void *local_30;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005e3c30;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if ((*(char *)(in_ECX + 0x1589) == '\0') || (*(char *)(in_ECX + 0x1588) == '\0')) {
    FUN_00403ad0("level_up",8);
    FUN_0048b100();
    local_c = 2;
    FUN_00489b00();
    local_c = 0xffffffff;
    if (0xf < local_38) {
      _free(local_4c);
    }
    FUN_00403ad0("try_again",9);
    FUN_0048b100();
    local_c = 3;
    FUN_00489b00();
    if (0xf < local_1c) {
      _free(local_30);
    }
    FUN_00489d50();
    FUN_00489d50();
    FUN_00489db0();
    *(undefined4 *)(in_ECX + 0x1474) = 3;
    ExceptionList = local_14;
    return;
  }
  FUN_0047e830();
  FUN_0047e830();
  FUN_00403890("game_win");
  FUN_0048b100();
  local_c = 0;
  FUN_00489b00();
  local_c = 0xffffffff;
  if (0xf < local_38) {
    _free(local_4c);
  }
  FUN_0047e830();
  FUN_0047e830();
  FUN_00403890("try_again");
  FUN_0048b100();
  local_c = 1;
  FUN_00489b00();
  if (0xf < local_38) {
    _free(local_4c);
  }
  FUN_00489d50();
  FUN_00489d50();
  FUN_00489db0();
  *(undefined4 *)(in_ECX + 0x1474) = 6;
  ExceptionList = local_14;
  return;
}


// rea decompile_all
// name: FUN_0047a320
// address: 0x47a320
// body: available
// range: 0x47a320-0x47a43a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047a320(void)

{
  void *pvVar1;
  uint uVar2;
  undefined4 *in_ECX;
  undefined1 auStack_12 [6];
  void *local_c;
  undefined1 *puStack_8;
  int local_4;
  
  puStack_8 = &LAB_005e6c18;
  local_c = ExceptionList;
  uVar2 = DAT_006245e0 ^ (uint)(auStack_12 + -0x12);
  ExceptionList = &local_c;
  *in_ECX = Sexy::cGame::vftable;
  in_ECX[0x22] = Sexy::cGame::vftable;
  in_ECX[0x28] = Sexy::cGame::vftable;
  local_4 = 4;
  FUN_00411010(uVar2);
  pvVar1 = (void *)in_ECX[0x2a];
  if (pvVar1 != (void *)0x0) {
    FUN_00410df0(pvVar1);
    _free(pvVar1);
    in_ECX[0x2a] = 0;
  }
  pvVar1 = (void *)in_ECX[0x5f8];
  if (pvVar1 != (void *)0x0) {
    FUN_0047e8f0();
    _free(pvVar1);
  }
  FUN_0040e240();
  in_ECX[0x58e] = 0;
  if (((void *)in_ECX[0x58c] != (void *)0x0) && (*(char *)(in_ECX + 0x58d) != '\0')) {
    _free((void *)in_ECX[0x58c]);
  }
  in_ECX[0x58b] = 0;
  in_ECX[0x58c] = 0;
  local_4._0_1_ = 2;
  FUN_00488800(in_ECX + 0x577);
  local_4._0_1_ = 1;
  _eh_vector_destructor_iterator_(in_ECX + 0x539,0x10,3,(_func_void_void_ptr *)&LAB_0047eb60);
  local_4 = (uint)local_4._1_3_ << 8;
  FUN_0047eba0(in_ECX + 0x28);
  local_4 = 0xffffffff;
  FUN_0049f400();
  ExceptionList = local_c;
  return;
}


// rea decompile_all
// name: FUN_0047ef00
// address: 0x47ef00
// body: available
// range: 0x47ef00-0x47f154 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0047f134) */

void FUN_0047ef00(void)

{
  void *_Memory;
  void *unaff_EBX;
  uint unaff_EBP;
  void *unaff_ESI;
  uint unaff_EDI;
  void *_Memory_00;
  void *_Memory_01;
  undefined1 auStack_56 [2];
  uint local_44;
  uint uStack_3c;
  uint uStack_34;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e3b80;
  local_c = ExceptionList;
  _Memory = (void *)(DAT_006245e0 ^ (uint)(auStack_56 + 2));
  ExceptionList = &local_c;
  LoadIconA(DAT_0062e8ec,(LPCSTR)0xff04);
  FUN_00403ad0();
  local_4 = 0;
  _Memory_01 = (void *)0x1;
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))();
  local_c = (void *)0xffffffff;
  if (0xf < uStack_34) {
    _free(unaff_EBX);
  }
  FUN_00403ad0("data/music/theme2.ogg");
  local_c = (void *)0x1;
  _Memory_00 = (void *)0x2;
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))();
  if (0xf < uStack_3c) {
    _free(unaff_ESI);
  }
  FUN_00403ad0("data/music/theme3.ogg",0x15);
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))(3,auStack_56 + 2);
  if (0xf < local_44) {
    _free(_Memory);
  }
  FUN_00403ad0("data/music/theme4.ogg",0x15);
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))(4,auStack_56 + -6);
  if (0xf < unaff_EBP) {
    _free(_Memory_01);
  }
  FUN_00403ad0("data/music/theme5.ogg",0x15);
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))(5,auStack_56 + -0xe);
  if (0xf < unaff_EDI) {
    _free(_Memory_00);
  }
  FUN_00403ad0("data/music/bonus.ogg",0x14);
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 4))(6,auStack_56 + 6);
  ExceptionList = (void *)0x0;
  return;
}


// rea decompile_all
// name: FUN_0047aef0
// address: 0x47aef0
// body: available
// range: 0x47aef0-0x47b013 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047aef0(undefined4 *param_1)

{
  char cVar1;
  char *pcVar2;
  int unaff_ESI;
  undefined1 local_50 [2];
  undefined1 auStack_4e [2];
  void *local_4c;
  undefined4 local_3c;
  uint local_38;
  char local_34 [32];
  uint local_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e5458;
  local_c = ExceptionList;
  local_14 = DAT_006245e0 ^ (uint)local_50;
  ExceptionList = &local_c;
  if (*(char *)(*(int *)(unaff_ESI + 0xa8) + 0x179) == '\0') {
    __snprintf(local_34,0x20,"%02d",*(undefined4 *)(unaff_ESI + 0x124),
               DAT_006245e0 ^ (uint)(local_50 + -4));
  }
  else {
    __snprintf(local_34,0x20,"%02d/%02d",*(undefined4 *)(unaff_ESI + 0x124),
               *(undefined4 *)(unaff_ESI + 0x128));
  }
  FUN_004d2800();
  pcVar2 = local_34;
  local_38 = 0xf;
  local_3c = 0;
  local_4c = (void *)((uint)local_4c & 0xffffff00);
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(local_34,(int)pcVar2 - (int)(local_34 + 1));
  local_4 = 0;
  FUN_004d3fa0(local_50,*param_1,param_1[1],0,0xffffffff,1,0,0xffffffff,0xffffffff);
  if (0xf < local_38) {
    _free(local_4c);
  }
  ExceptionList = local_c;
  __security_check_cookie(local_14 ^ (uint)local_50);
  return;
}


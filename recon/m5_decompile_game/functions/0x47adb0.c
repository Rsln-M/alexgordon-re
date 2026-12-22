// rea decompile_all
// name: FUN_0047adb0
// address: 0x47adb0
// body: available
// range: 0x47adb0-0x47aee8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047adb0(undefined4 param_1,undefined4 *param_2)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  uint uVar4;
  int unaff_ESI;
  uint uVar5;
  undefined1 auStack_50 [2];
  undefined1 auStack_4e [2];
  undefined1 local_4c [4];
  void *local_48;
  undefined4 local_38;
  uint local_34;
  char local_30 [32];
  uint local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e5488;
  local_c = ExceptionList;
  local_10 = DAT_006245e0 ^ (uint)auStack_50;
  ExceptionList = &local_c;
  uVar4 = (uint)*(ushort *)(*(int *)(unaff_ESI + 0xa8) + 0x17a) * 1000;
  uVar5 = 0;
  uVar2 = 0;
  if (*(uint *)(unaff_ESI + 0xa4) < uVar4) {
    uVar5 = (uVar4 - *(uint *)(unaff_ESI + 0xa4)) / 1000;
    uVar2 = uVar5 / 0x3c;
    uVar5 = uVar5 % 0x3c;
  }
  __snprintf(local_30,0x20,"%02d:%02d",uVar2,uVar5,DAT_006245e0 ^ (uint)(auStack_50 + -8));
  FUN_004d2800();
  pcVar3 = local_30;
  local_34 = 0xf;
  local_38 = 0;
  local_48 = (void *)((uint)local_48 & 0xffffff00);
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(local_30,(int)pcVar3 - (int)(local_30 + 1));
  local_4 = 0;
  FUN_004d3fa0(local_4c,*param_2,param_2[1],0,0xffffffff,1,0,0xffffffff,0xffffffff);
  if (0xf < local_34) {
    _free(local_48);
  }
  ExceptionList = local_c;
  __security_check_cookie(local_10 ^ (uint)auStack_50);
  return;
}


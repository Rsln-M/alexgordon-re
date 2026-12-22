// rea decompile_all
// name: FUN_0047ddc0
// address: 0x47ddc0
// body: available
// range: 0x47ddc0-0x47e077 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047ddc0(void)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  uint *in_ECX;
  uint uVar4;
  int *in_EDX;
  undefined4 extraout_EDX;
  undefined4 local_9c;
  undefined3 local_98;
  undefined1 uStack_95;
  undefined3 local_94;
  undefined1 uStack_91;
  undefined3 local_90;
  undefined1 uStack_8d;
  undefined3 local_8c;
  undefined1 uStack_89;
  float local_88;
  float local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 local_70 [4];
  void *local_6c;
  undefined4 local_5c;
  uint local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  char local_34 [32];
  uint local_14;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e53e8;
  local_c = ExceptionList;
  local_14 = DAT_006245e0 ^ (uint)&local_9c;
  ExceptionList = &local_c;
  if (in_ECX[1] != 0) {
    uVar2 = *in_ECX;
    uVar4 = in_ECX[1] - uVar2;
    if (uVar4 < 200) {
      local_9c = (float)((uVar4 * 0xff) / 200);
    }
    else if ((999 < uVar2) || (local_9c = 0.0, (uVar2 / 0x50 & 1) == 0)) {
      local_9c = 3.57331e-43;
    }
    FUN_004d2860(DAT_006245e0 ^ (uint)(local_70 + -0x3c));
    FUN_004af570(0xff,extraout_EDX);
    FUN_004d2810();
    FUN_004d2c50(in_ECX[0x11] + *in_EDX,in_ECX[0x12] + in_EDX[1]);
    __snprintf(local_34,0x20,"%d:%02d",(*in_ECX / 1000) / 0x3c,(*in_ECX / 1000) % 0x3c);
    FUN_004d2800();
    pcVar3 = local_34;
    local_58 = 0xf;
    local_5c = 0;
    local_6c = (void *)((uint)local_6c & 0xffffff00);
    do {
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    FUN_00403ad0(local_34,(int)pcVar3 - (int)(local_34 + 1));
    local_4 = 0;
    FUN_004d3fa0(local_70,in_ECX[0x14] + *in_EDX,in_ECX[0x15] + in_EDX[1],0xffffffff,0,1,0,
                 0xffffffff,0xffffffff);
    local_4 = 0xffffffff;
    if (0xf < local_58) {
      _free(local_6c);
    }
    local_80 = 0;
    local_7c = 0;
    local_78 = 0;
    local_74 = 0;
    _local_8c = CONCAT13((undefined1)local_9c,0xffffff);
    _local_90 = CONCAT13((undefined1)local_9c,0xffffff);
    _local_94 = CONCAT13((undefined1)local_9c,0xffffff);
    _local_98 = CONCAT13((undefined1)local_9c,0xffffff);
    local_88 = (float)(int)(in_ECX[3] + *in_EDX);
    local_84 = (float)(int)(in_ECX[4] + in_EDX[1]);
    local_5c = 0;
    local_6c = (void *)((uint)local_6c & 0xffffff00);
    local_58 = 0xf;
    local_4c = (float)(int)in_ECX[5] + local_88;
    local_9c = local_84 + (float)(int)in_ECX[6];
    local_54 = local_88;
    local_50 = local_84;
    local_48 = local_84;
    local_44 = local_4c;
    local_40 = local_9c;
    local_3c = local_88;
    local_38 = local_9c;
    FUN_004019d0(*(undefined4 *)(in_ECX[7] + 4),0,0,0,(int)in_ECX[8] >> 10);
    FUN_004d2860();
  }
  ExceptionList = local_c;
  __security_check_cookie(local_14 ^ (uint)&local_9c);
  return;
}


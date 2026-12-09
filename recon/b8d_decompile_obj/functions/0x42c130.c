// rea decompile_all
// name: FUN_0042c130
// address: 0x42c130
// body: available
// range: 0x42c130-0x42c27f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c130(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined1 auStackY_a4 [128];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e758b;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_0049f280(DAT_006245e0 ^ (uint)(auStackY_a4 + 0x88));
  if ((void *)param_1[1] != (void *)0x0) {
    _free((void *)param_1[1]);
  }
  puVar2 = (undefined4 *)param_1[6];
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = cParticleSystem::vftable;
    _free((void *)puVar2[2]);
    _free((void *)puVar2[4]);
    _free(puVar2);
  }
  *param_1 = 100;
  iVar1 = thunk_FUN_005c324a(0x3390);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar3 = 99;
    puVar2 = (undefined4 *)(iVar1 + 0x4c);
    do {
      puVar2[-0x12] = 0;
      *(undefined2 *)((int)puVar2 + -0x42) = 0;
      *(undefined2 *)(puVar2 + -0x11) = 0;
      *(undefined2 *)((int)puVar2 + -0x3e) = 0;
      *(undefined2 *)(puVar2 + -0x10) = 0;
      *(undefined2 *)((int)puVar2 + -0x3a) = 0;
      *(undefined2 *)(puVar2 + -0xf) = 0;
      *(undefined2 *)((int)puVar2 + -0x36) = 0;
      *(undefined2 *)(puVar2 + -0xe) = 0;
      *(undefined2 *)((int)puVar2 + -0x4a) = 0;
      *(undefined2 *)(puVar2 + -0x13) = 0;
      puVar2[6] = 0x3f800000;
      puVar2[5] = 0x3f800000;
      puVar2[-2] = 0;
      puVar2[7] = 0x3f800000;
      puVar2[-1] = 0;
      *puVar2 = 0;
      puVar2[1] = 0;
      *(undefined1 *)(puVar2 + 2) = 0;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[-5] = 0;
      *(undefined1 *)(puVar2 + -3) = 0;
      puVar2 = puVar2 + 0x21;
      iVar3 = iVar3 + -1;
    } while (-1 < iVar3);
  }
  param_1[1] = iVar1;
  puVar2 = (undefined4 *)FUN_005c324a(0x24);
  local_4 = 0;
  if (puVar2 == (undefined4 *)0x0) {
    param_1[6] = 0;
  }
  else {
    *puVar2 = cParticleSystem::vftable;
    FUN_004315e0(300);
    param_1[6] = puVar2;
  }
  ExceptionList = local_c;
  return;
}


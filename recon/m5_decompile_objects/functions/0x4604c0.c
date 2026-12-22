// rea decompile_all
// name: FUN_004604c0
// address: 0x4604c0
// body: available
// range: 0x4604c0-0x460968 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004604c0(void)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  int in_ECX;
  undefined1 auStack_2e [2];
  float local_28;
  float local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005e6cab;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  FUN_00408030(DAT_006245e0 ^ (uint)(auStack_2e + -10));
  *(undefined4 *)(in_ECX + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(in_ECX + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(int *)(in_ECX + 0x1e8) = _DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(int *)(in_ECX + 0x1ec) = _DAT_00665898;
  cVar1 = FUN_0048ffd0("eye_plate","image",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  iVar2 = FUN_0040e3f0(&DAT_00665698,0);
  *(undefined4 *)(in_ECX + 0x1e4) = *(undefined4 *)(iVar2 + 0x84);
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(float *)(in_ECX + 500) = (float)_DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(float *)(in_ECX + 0x1f8) = (float)_DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(float *)(in_ECX + 0x1fc) = (float)_DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(float *)(in_ECX + 0x200) = (float)_DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(float *)(in_ECX + 0x204) = (float)_DAT_00665898;
  cVar1 = FUN_0048ffd0(&PTR_DAT_005f03c8,"image",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  iVar2 = FUN_0040e3f0(&DAT_00665698,0);
  *(undefined4 *)(in_ECX + 0x1f0) = *(undefined4 *)(iVar2 + 0x84);
  *(undefined4 *)(in_ECX + 0x208) = *(undefined4 *)(in_ECX + 0x1f8);
  *(undefined4 *)(in_ECX + 0x20c) = *(undefined4 *)(in_ECX + 0x1fc);
  *(undefined4 *)(in_ECX + 0x210) = *(undefined4 *)(in_ECX + 0x200);
  *(undefined4 *)(in_ECX + 0x214) = *(undefined4 *)(in_ECX + 0x204);
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(int *)(in_ECX + 0x21c) = _DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(int *)(in_ECX + 0x220) = _DAT_00665898;
  cVar1 = FUN_0048ffd0("crystal","image",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  iVar2 = FUN_0040e3f0(&DAT_00665698,0);
  *(undefined4 *)(in_ECX + 0x218) = *(undefined4 *)(iVar2 + 0x84);
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(int *)(in_ECX + 0x228) = _DAT_00665898;
  cVar1 = FUN_004901a0("data\\objects\\entrance\\entrance.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(int *)(in_ECX + 0x22c) = _DAT_00665898;
  cVar1 = FUN_0048ffd0(&DAT_005fef90,"image",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  iVar2 = FUN_0040e3f0(&DAT_00665698,0);
  *(undefined4 *)(in_ECX + 0x224) = *(undefined4 *)(iVar2 + 0x84);
  cVar1 = FUN_0048ffd0(&DAT_005fef90,"blink",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  iVar2 = FUN_0040e4f0();
  *(undefined4 *)(in_ECX + 900) = *(undefined4 *)(iVar2 + 0x84);
  *(undefined4 *)(in_ECX + 0x398) = 0;
  local_20 = (undefined4 *)0x20;
  local_1c = 0x20;
  FUN_00460970(in_ECX,*(undefined4 *)(*(int *)(in_ECX + 0x2c) + 8),&local_20);
  local_28 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
  local_24 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
  local_1c = 0x20;
  local_20 = (undefined4 *)0x20;
  FUN_00470410(*(undefined4 *)(*(int *)(in_ECX + 0x2c) + 8),&local_20,in_ECX + 0x1c,&local_28);
  puVar3 = (undefined4 *)FUN_005c324a(0x24);
  local_c = 0;
  local_20 = puVar3;
  if (puVar3 == (undefined4 *)0x0) {
    puVar3 = (undefined4 *)0x0;
  }
  else {
    *puVar3 = cParticleSystem::vftable;
    FUN_004315e0(500);
  }
  *(undefined4 **)(in_ECX + 0x278) = puVar3;
  FUN_004316c0();
  *(undefined4 *)(in_ECX + 0x388) = 0;
  *(undefined4 *)(in_ECX + 0x394) = 0;
  *(undefined1 *)(in_ECX + 0x38c) = 0;
  *(undefined4 *)(in_ECX + 0x390) = 0;
  ExceptionList = local_14;
  return;
}


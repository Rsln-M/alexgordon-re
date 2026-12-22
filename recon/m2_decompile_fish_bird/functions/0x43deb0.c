// rea decompile_all
// name: FUN_0043deb0
// address: 0x43deb0
// body: available
// range: 0x43deb0-0x43e089 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043deb0(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  int in_ECX;
  
  FUN_00442d20(param_1,param_2);
  FUN_004012d0("fly_empty");
  FUN_004012d0("fly_bomb");
  FUN_004012d0("sleep");
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x98) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x9c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0xa0) = _DAT_0066589c;
  cVar1 = FUN_0048ffd0("param",&DAT_005fd8e0,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = '\0';
  }
  else if (DAT_00665698 != '\0') {
    uVar2 = FUN_0040e3f0(&DAT_00665698,0);
    *(undefined4 *)(in_ECX + 0xa4) = uVar2;
    goto LAB_0043dfa6;
  }
  *(undefined4 *)(in_ECX + 0xa4) = 0;
LAB_0043dfa6:
  cVar1 = FUN_0048ffd0("sound",&DAT_005fd8e8,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = '\0';
  }
  _strncpy((char *)(in_ECX + 0xa8),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound","attack",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = '\0';
  }
  _strncpy((char *)(in_ECX + 200),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound",&DAT_005fd900,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = '\0';
  }
  _strncpy((char *)(in_ECX + 0xe8),&DAT_00665698,0x20);
  return;
}


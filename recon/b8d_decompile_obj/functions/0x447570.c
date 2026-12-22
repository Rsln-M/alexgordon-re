// rea decompile_all
// name: FUN_00447570
// address: 0x447570
// body: available
// range: 0x447570-0x447a71 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00447570(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int in_ECX;
  
  FUN_00442d20(param_1,param_2);
  FUN_004012d0(&DAT_005fcf50);
  FUN_004012d0(&DAT_005fcc44);
  FUN_004012d0("attack");
  FUN_004012d0("sleep");
  FUN_004012d0(&DAT_005fdca4);
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x150) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x154) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x158) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x15c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x160) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x164) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x168) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x16c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x170) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x174) = _DAT_0066589c;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x194) = DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x195) = DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x196) = DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined2 *)(in_ECX + 0x192) = _DAT_00665898;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x178) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x17c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x188) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x18c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x180) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x184) = _DAT_0066589c;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 400) = DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x191) = DAT_00665898;
  cVar1 = FUN_0048ffd0("sound",&DAT_005fd900,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0x130),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound",&DAT_005fd8e8,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0xd0),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound","attack",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0xf0),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound",&DAT_005fdde0,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0x110),&DAT_00665698,0x20);
  return;
}


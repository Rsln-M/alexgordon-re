// rea decompile_all
// name: FUN_0044f920
// address: 0x44f920
// body: available
// range: 0x44f920-0x450031 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044f920(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int in_ECX;
  
  FUN_00442d20(param_1,param_2);
  FUN_004012d0("idle0");
  FUN_004012d0("idle1");
  FUN_004012d0("idle2");
  FUN_004012d0("idle3");
  FUN_004012d0(&DAT_005fcf7c);
  FUN_004012d0(&DAT_005fcbe4);
  FUN_004012d0("attack_intro");
  FUN_004012d0("attack_outro");
  FUN_004012d0("hit_prefix");
  FUN_004012d0("hit_start");
  FUN_004012d0("hit_process");
  FUN_004012d0("hit_postfix");
  FUN_004012d0("hit_delay");
  FUN_004012d0("throw_in");
  FUN_004012d0("throw_out");
  FUN_004012d0("throw_delay");
  FUN_004012d0("sleep");
  FUN_004012d0("sleep_out");
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x240) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x244) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x248) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x24c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x250) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x254) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 600) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x25c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x264) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x268) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x26c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x270) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x260) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x274) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x278) = _DAT_0066589c;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x27c) = _DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x29c) = _DAT_00665898;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x2a0) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x23c) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x298) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x280) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x284) = _DAT_0066589c;
  cVar1 = FUN_00490140(param_2);
  if (cVar1 == '\0') {
    _DAT_0066589c = 0;
  }
  *(undefined4 *)(in_ECX + 0x28c) = _DAT_0066589c;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x288) = DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x2a4) = DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x290) = _DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(in_ECX + 0x294) = _DAT_00665898;
  cVar1 = FUN_004901a0(param_2);
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined1 *)(in_ECX + 0x289) = DAT_00665898;
  cVar1 = FUN_0048ffd0("sound",&DAT_005fd8e8,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0x2a5),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound",&DAT_005fe5ec,&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0x2c5),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound","attack",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0x2e5),&DAT_00665698,0x20);
  cVar1 = FUN_0048ffd0("sound","sleep",&DAT_00665698,0x200);
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy((char *)(in_ECX + 0x305),&DAT_00665698,0x20);
  FUN_00496ee0(param_2);
  FUN_00496ee0(param_2);
  return;
}


// rea decompile_all
// name: FUN_004111f0
// address: 0x4111f0
// body: available
// range: 0x4111f0-0x4114ee inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004111f0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  FUN_004012d0(&DAT_005fcbe4);
  FUN_004012d0("stand");
  FUN_004012d0(&DAT_005fcbf0);
  FUN_004012d0("crouch");
  FUN_004012d0("brake");
  FUN_004012d0("jump_up");
  FUN_004012d0("jump_down");
  FUN_004012d0("jump_double");
  FUN_004012d0("idle2");
  FUN_004012d0("idle3");
  FUN_004012d0("idle3_in");
  FUN_004012d0(&DAT_005fcc44);
  FUN_004012d0("swim_idle");
  FUN_004012d0("swim_idle_in");
  FUN_004012d0("tunnel");
  FUN_004012d0("tunnel_in");
  FUN_004012d0(&DAT_005fcc7c);
  FUN_004012d0("damage");
  FUN_004012d0(&PTR_DAT_005fcc8c);
  FUN_004012d0(&DAT_005fcc90);
  FUN_004012d0("stair");
  FUN_004012d0("h_rope");
  FUN_004012d0("v_rope");
  FUN_004012d0("d_rope");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  FUN_00496ee0("data\\objects\\hero\\cat.ini");
  iVar2 = FUN_004969f0(DAT_0062f24c,"HERO_AIR_CHARGE");
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = FUN_004967f0();
  }
  uVar1 = DAT_0062f24c;
  *(undefined4 *)(param_1 + 0x1074) = uVar3;
  iVar2 = FUN_004969f0(uVar1,"HERO_WATER_IDLE");
  if (iVar2 == 0) {
    *(undefined4 *)(param_1 + 0x107c) = 0;
    return;
  }
  uVar3 = FUN_004967f0();
  *(undefined4 *)(param_1 + 0x107c) = uVar3;
  return;
}


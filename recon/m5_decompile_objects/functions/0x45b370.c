// rea decompile_all
// name: FUN_0045b370
// address: 0x45b370
// body: available
// range: 0x45b370-0x45b447 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0045b370(undefined1 *param_1)

{
  undefined1 in_AL;
  char cVar1;
  undefined4 in_ECX;
  uint uVar2;
  
  *param_1 = in_AL;
  cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined2 *)(param_1 + 2) = _DAT_00665898;
  cVar1 = FUN_0048ffd0();
  if (cVar1 == '\0') {
    DAT_00665698 = 0;
  }
  _strncpy(param_1 + 4,&DAT_00665698,0x80);
  FUN_004012d0(in_ECX);
  cVar1 = FUN_004901a0("data\\objects\\bonus\\bonus.ini");
  if (cVar1 == '\0') {
    _DAT_00665898 = 0;
  }
  *(undefined4 *)(param_1 + 0xa0) = _DAT_00665898;
  uVar2 = 0;
  do {
    FUN_0045ae60(uVar2);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 2);
  return;
}


// rea decompile_all
// name: FUN_004591a0
// address: 0x4591a0
// body: available
// range: 0x4591a0-0x45922f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004591a0(char *param_1)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  char *local_20 [8];
  
  pcVar2 = param_1;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0(param_1,(int)pcVar2 - (int)(param_1 + 1));
  local_20[0] = "sleep";
  local_20[1] = "wake_up";
  local_20[2] = "idle1";
  local_20[3] = "idle2";
  local_20[4] = "idle3";
  local_20[5] = "idle4";
  local_20[6] = "idle5";
  local_20[7] = "idle6";
  uVar3 = 0;
  do {
    FUN_004012d0(local_20[uVar3]);
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  return;
}


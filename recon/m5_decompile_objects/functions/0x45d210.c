// rea decompile_all
// name: FUN_0045d210
// address: 0x45d210
// body: available
// range: 0x45d210-0x45d343 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0045d210(void)

{
  int iVar1;
  int in_ECX;
  uint uVar2;
  int iVar3;
  int local_20 [8];
  
  iVar3 = *(int *)(in_ECX + 0x170);
  local_20[4] = 0xc;
  local_20[5] = 0xd;
  local_20[6] = 1;
  local_20[7] = 0;
  local_20[1] = 0;
  local_20[2] = 0;
  local_20[3] = 0;
  if (*(int *)(iVar3 + 0x68) < 3) {
    local_20[0] = ((3 - *(int *)(iVar3 + 0x68)) * 0x15) / 3;
    if (4.0 <= *(float *)(iVar3 + 0x6c)) {
      local_20[1] = 0x2d;
    }
    else {
      local_20[1] = FUN_005de530();
    }
  }
  else {
    local_20[0] = 5;
    if (4.0 <= *(float *)(iVar3 + 0x6c)) {
      local_20[1] = 0x14;
    }
    else {
      local_20[1] = FUN_005de530();
    }
  }
  iVar1 = *(int *)(iVar3 + 0x58) * 0x343fd + 0x269ec3;
  *(int *)(iVar3 + 0x58) = iVar1;
  iVar3 = 0;
  local_20[2] = 100;
  local_20[3] = 500;
  uVar2 = 0;
  do {
    iVar3 = iVar3 + local_20[uVar2];
    if ((int)((iVar1 >> 0x10 & 0x7fffU) * 1000) >> 0xf < iVar3) {
      return local_20[uVar2 + 4];
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  return 0;
}


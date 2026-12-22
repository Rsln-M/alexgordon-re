// rea decompile_all
// name: FUN_00428f30
// address: 0x428f30
// body: available
// range: 0x428f30-0x429140 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00428f30(void)

{
  int in_ECX;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  
  FUN_00404d00(&local_30);
  local_38 = local_30;
  local_34 = local_2c;
  local_3c = local_2c;
  local_40 = local_30;
  if (local_30 <= local_28) {
    if (local_30 < local_28) {
      local_38 = local_28;
    }
  }
  else {
    local_40 = local_28;
  }
  if (local_2c <= local_24) {
    if (local_2c < local_24) {
      local_34 = local_24;
    }
  }
  else {
    local_3c = local_24;
  }
  if (local_40 <= local_20) {
    if (local_20 <= local_38) {
      local_20 = local_40;
    }
    else {
      local_38 = local_20;
      local_20 = local_40;
    }
  }
  if (local_3c <= local_1c) {
    if (local_1c <= local_34) {
      local_1c = local_3c;
    }
    else {
      local_34 = local_1c;
      local_1c = local_3c;
    }
  }
  if (local_20 <= local_18) {
    if (local_38 < local_18) {
      local_38 = local_18;
    }
    local_18 = local_20;
  }
  if (local_1c <= local_14) {
    if (local_34 < local_14) {
      local_34 = local_14;
    }
    local_14 = local_1c;
  }
  if (local_18 <= local_10) {
    if (local_38 < local_10) {
      local_38 = local_10;
    }
    local_10 = local_18;
  }
  if (local_14 <= local_c) {
    if (local_34 < local_c) {
      local_34 = local_c;
    }
    local_c = local_14;
  }
  *(float *)(in_ECX + 0x1c0) = local_10;
  *(float *)(in_ECX + 0x1c4) = local_c;
  *(float *)(in_ECX + 0x1c8) = local_38 - local_10;
  *(float *)(in_ECX + 0x1cc) = local_34 - local_c;
  return;
}


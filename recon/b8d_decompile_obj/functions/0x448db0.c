// rea decompile_all
// name: FUN_00448db0
// address: 0x448db0
// body: available
// range: 0x448db0-0x448f48 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00448db0(int *param_1)

{
  float fVar1;
  int in_ECX;
  code *pcVar2;
  undefined4 local_24;
  float fStack_20;
  float fStack_1c;
  float local_18;
  float fStack_14;
  float local_10;
  float local_c;
  
  if (*(short *)(param_1[0xb] + 4) == 0x3e9) {
    if (*(char *)(in_ECX + 0x4e8) == '\x01') {
      local_24 = 0;
    }
    else {
      (**(code **)(*param_1 + 0x60))(&local_18);
      (**(code **)(*param_1 + 0x68))(&local_24,&fStack_14);
      if (*(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x1cc) * 0.5
          <= fStack_1c + fStack_14 + local_c) {
        local_24 = 0x41200000;
      }
      else {
        local_24 = 0xc1200000;
      }
      do {
        fVar1 = (fStack_20 + local_18 + local_10 * 0.5) -
                (*(float *)(in_ECX + 0x1c8) * 0.5 +
                *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc));
      } while ((fVar1 == 0.0) || (0.0 < fVar1));
    }
    pcVar2 = *(code **)(*param_1 + 0x94);
  }
  else {
    if ((*(byte *)(param_1 + 0x1b) & 4) == 0) {
      return;
    }
    pcVar2 = *(code **)(*param_1 + 0x94);
    local_10 = 0.0;
    local_c = 0.0;
  }
  (*pcVar2)(0xbf800000);
  return;
}


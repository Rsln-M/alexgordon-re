// rea decompile_all
// name: FUN_00439960
// address: 0x439960
// body: available
// range: 0x439960-0x439b90 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439960(void)

{
  float *pfVar1;
  int *in_ECX;
  uint uVar2;
  float local_5a4;
  float local_5a0;
  float local_59c;
  float local_598;
  float local_594;
  float local_590;
  float local_58c;
  float local_588;
  float local_584;
  float local_580;
  float local_57c;
  undefined1 local_578 [104];
  float local_510 [320];
  uint local_10;
  
  local_5a4 = (float)in_ECX[0x74];
  local_5a0 = (float)in_ECX[0x75];
  local_59c = (float)in_ECX[3];
  local_598 = (float)in_ECX[4];
  if ((*(byte *)(in_ECX + 0x86) & 0x60) != 0) {
    uVar2 = 0;
    local_10 = 0;
    FUN_00439600(local_510);
    FUN_0043aa00(in_ECX[0x1c] + 0x120,local_578);
    if (local_10 != 0) {
      do {
        pfVar1 = local_510 + uVar2 * 5;
        if (local_510[uVar2 * 5 + 2] < 0.0) {
          local_590 = -local_510[uVar2 * 5 + 2] * *pfVar1;
          local_58c = -local_510[uVar2 * 5 + 2] * local_510[uVar2 * 5 + 1];
          local_59c = local_59c + local_590;
          local_598 = local_598 + local_58c;
        }
        local_594 = local_5a4 * *pfVar1 + local_510[uVar2 * 5 + 1] * local_5a0;
        if (local_594 < 0.0) {
          if (0.0 < local_510[uVar2 * 5 + 2]) {
            local_594 = local_510[uVar2 * 5 + 2];
            local_588 = local_594 * local_5a4;
            local_584 = local_594 * local_5a0;
            local_59c = local_588 + local_59c;
            local_598 = local_584 + local_598;
          }
          local_580 = local_5a4;
          local_57c = local_5a0;
          FUN_004394a0(in_ECX[0x88],in_ECX[0x89]);
          local_5a4 = local_580 + local_5a4;
          local_5a0 = local_57c + local_5a0;
        }
        (**(code **)(*in_ECX + 0x38))(pfVar1,&local_59c,&local_5a4);
        if (uVar2 + 1 < local_10) {
          local_10 = uVar2 + 1;
        }
        uVar2 = local_10;
        FUN_00439600(local_510);
        FUN_0043aa00(in_ECX[0x1c] + 0x120,local_578);
      } while (uVar2 != local_10);
    }
  }
  return;
}


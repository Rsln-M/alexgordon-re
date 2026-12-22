// rea decompile_all
// name: FUN_0045d7f0
// address: 0x45d7f0
// body: available
// range: 0x45d7f0-0x45d8d8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d7f0(int param_1)

{
  float *pfVar1;
  int iVar2;
  uint uVar3;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  
  if (((*(int *)(param_1 + 4) != 0) && (*(char *)(param_1 + 0x23e) != '\0')) &&
     (iVar2 = (**(code **)(**(int **)(param_1 + 4) + 0x3c))(), 3 < *(uint *)(iVar2 + 0x1d0))) {
    FUN_0045e970();
    uVar3 = 0;
    if (*(int *)(iVar2 + 0x1d0) != 0) {
      do {
        (**(code **)(**(int **)(*(int *)(iVar2 + 0x1c8) + uVar3 * 4) + 0x60))(&fStack_20);
        fStack_18 = *(float *)(param_1 + 0x1d8);
        uVar3 = uVar3 + 1;
        fStack_14 = *(float *)(param_1 + 0x1dc);
        fStack_20 = fStack_20 - fStack_18;
        fStack_1c = fStack_1c - fStack_14;
        pfVar1 = (float *)(*(int *)(param_1 + 0x24c) + *(int *)(param_1 + 0x254) * 8);
        *pfVar1 = fStack_20;
        pfVar1[1] = fStack_1c;
        *(int *)(param_1 + 0x254) = *(int *)(param_1 + 0x254) + 1;
        fStack_10 = fStack_20;
        fStack_c = fStack_1c;
      } while (uVar3 < *(uint *)(iVar2 + 0x1d0));
    }
    FUN_0045e8a0();
  }
  return;
}


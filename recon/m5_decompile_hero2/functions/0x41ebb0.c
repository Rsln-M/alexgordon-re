// rea decompile_all
// name: FUN_0041ebb0
// address: 0x41ebb0
// body: available
// range: 0x41ebb0-0x41ec57 inclusive
// range: 0x41ec60-0x41ed3e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041ebb0(int param_1)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  float unaff_retaddr;
  float fStack_c;
  float afStack_8 [2];
  
  if ((*(byte *)(*(int *)(param_1 + 0xef4) + 0x1f0) & 1) == 0) {
    iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0xef4) + 4) + 0x3c))();
    (**(code **)(*(int *)**(undefined4 **)(iVar3 + 0x1c8) + 0x70))(afStack_8);
    fVar1 = *(float *)(param_1 + 0xc);
    fVar2 = (*(float *)(param_1 + 0x1c4) + *(float *)(param_1 + 0x10) + *(float *)(param_1 + 0xf1c))
            - afStack_8[0];
    FUN_0041f840();
    uVar5 = 1;
    if (1 < *(uint *)(iVar3 + 0x1d0)) {
      do {
        iVar4 = (**(code **)(**(int **)(*(int *)(iVar3 + 0x1c8) + -4 + uVar5 * 4) + 0x48))();
        unaff_retaddr = *(float *)(iVar4 + 0x1e8) + unaff_retaddr;
        iVar4 = *(int *)(*(int *)(iVar3 + 0x1c8) + uVar5 * 4);
        *(undefined1 *)(iVar4 + 0x1f2) = 1;
        *(float *)(iVar4 + 0xc) =
             (unaff_retaddr * (fVar1 - fStack_c) + fStack_c) -
             (*(float *)(iVar4 + 0x1c0) + *(float *)(iVar4 + 0x1c8) * 0.5);
        *(float *)(iVar4 + 0x10) =
             (fVar2 * unaff_retaddr + afStack_8[0]) -
             (*(float *)(iVar4 + 0x1c4) + *(float *)(iVar4 + 0x1cc) * 0.5);
        *(undefined4 *)(iVar4 + 0x1d0) = 0;
        *(undefined4 *)(iVar4 + 0x1d4) = 0;
        if (-2.0 < unaff_retaddr - *(float *)(param_1 + 0xf14)) {
          return;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < *(uint *)(iVar3 + 0x1d0));
    }
  }
  return;
}


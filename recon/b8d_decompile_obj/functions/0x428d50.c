// rea decompile_all
// name: FUN_00428d50
// address: 0x428d50
// body: available
// range: 0x428d50-0x428ea1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00428d50(void)

{
  int iVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  int in_ECX;
  uint uVar5;
  
  if (*(char *)(in_ECX + 0x1c0) != '\0') {
    iVar4 = *(int *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c);
    fVar2 = *(float *)(iVar4 + 0x1c0) + *(float *)(iVar4 + 0xc);
    fVar3 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    if ((NAN(fVar3) || NAN(fVar2)) || fVar3 < fVar2 == (fVar3 == fVar2)) {
      if (*(float *)(iVar4 + 0x1c8) + fVar2 <= fVar3) {
        return;
      }
    }
    else if (fVar3 + *(float *)(in_ECX + 0x1c) <= fVar2) {
      return;
    }
    fVar2 = *(float *)(iVar4 + 0x1c4) + *(float *)(iVar4 + 0x10);
    fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
    if ((NAN(fVar3) || NAN(fVar2)) || fVar3 < fVar2 == (fVar3 == fVar2)) {
      if (*(float *)(iVar4 + 0x1cc) + fVar2 <= fVar3) {
        return;
      }
    }
    else if (fVar3 + *(float *)(in_ECX + 0x20) <= fVar2) {
      return;
    }
    *(undefined1 *)(in_ECX + 0x1c0) = 0;
    (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x38))();
    if (((*(int **)(in_ECX + 4) != (int *)0x0) &&
        (iVar4 = (**(code **)(**(int **)(in_ECX + 4) + 0x3c))(), iVar4 != 0)) &&
       (uVar5 = 0, *(int *)(iVar4 + 0x1d0) != 0)) {
      do {
        iVar1 = *(int *)(*(int *)(iVar4 + 0x1c8) + uVar5 * 4);
        if (*(short *)(*(int *)(iVar1 + 0x2c) + 4) == 0xd4) {
          *(undefined2 *)(iVar1 + 0x6c) = 0;
          *(undefined1 *)(iVar1 + 0x1c0) = 0;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 < *(uint *)(iVar4 + 0x1d0));
    }
  }
  return;
}


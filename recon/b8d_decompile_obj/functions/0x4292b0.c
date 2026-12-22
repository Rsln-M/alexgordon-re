// rea decompile_all
// name: FUN_004292b0
// address: 0x4292b0
// body: available
// range: 0x4292b0-0x4292fc inclusive
// range: 0x429300-0x4293d1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004292b0(void)

{
  int iVar1;
  int in_ECX;
  int *piVar2;
  uint uVar3;
  float10 fVar4;
  undefined1 auStack_24 [12];
  undefined1 auStack_18 [4];
  undefined1 auStack_14 [16];
  
  FUN_00408030();
  *(undefined4 *)(in_ECX + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(in_ECX + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
  if (*(int **)(in_ECX + 4) != (int *)0x0) {
    iVar1 = (**(code **)(**(int **)(in_ECX + 4) + 0x3c))();
    uVar3 = 0;
    if (*(uint *)(iVar1 + 0x1d0) != 0) {
      piVar2 = *(int **)(iVar1 + 0x1c8);
      do {
        if (in_ECX == *piVar2) break;
        uVar3 = uVar3 + 1;
        piVar2 = piVar2 + 1;
      } while (uVar3 < *(uint *)(iVar1 + 0x1d0));
    }
    *(uint *)(in_ECX + 0x1ec) = uVar3;
    if (uVar3 < *(int *)(iVar1 + 0x1d0) - 1U) {
      (**(code **)(**(int **)(*(int *)(iVar1 + 0x1c8) + 4 + uVar3 * 4) + 0x60))(auStack_18);
      (**(code **)(**(int **)(*(int *)(iVar1 + 0x1c8) + 4 + uVar3 * 4) + 0x68))
                (auStack_24,auStack_14);
      fVar4 = (float10)FUN_005deba0();
      *(float *)(in_ECX + 0x1e8) = (float)fVar4;
    }
  }
  return;
}


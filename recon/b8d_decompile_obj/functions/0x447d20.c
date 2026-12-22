// rea decompile_all
// name: FUN_00447d20
// address: 0x447d20
// body: available
// range: 0x447d20-0x447e74 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00447d20(void)

{
  short sVar1;
  int *piVar2;
  float fVar3;
  int iVar4;
  int *unaff_EBX;
  uint uVar5;
  float10 fVar6;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float local_10;
  float fStack_c;
  
  iVar4 = unaff_EBX[0x1c];
  uVar5 = 0;
  if (*(int *)(iVar4 + 0xbc) != 0) {
    do {
      piVar2 = *(int **)(*(int *)(iVar4 + 0xb4) + uVar5 * 4);
      if ((((*(ushort *)(piVar2 + 0xc) & 1) != 0) && ((*(ushort *)(piVar2 + 0xc) & 2) != 0)) &&
         ((sVar1 = *(short *)(piVar2[0xb] + 4), sVar1 == 0x3e9 ||
          ((sVar1 == 0x45f || (sVar1 == 0x462)))))) {
        (**(code **)(*unaff_EBX + 0x70))(&local_10);
        (**(code **)(*piVar2 + 0x70))(&fStack_1c);
        fStack_18 = fStack_18 - local_10;
        fStack_14 = fStack_14 - fStack_c;
        fVar3 = fStack_14 * fStack_14 + fStack_18 * fStack_18;
        if (fVar3 < 22500.0) {
          fVar6 = (float10)FUN_005deba0();
          fStack_1c = (float)fVar6;
          if (0.001 < fStack_1c) {
            fStack_1c = ((22500.0 - fVar3) * 5.0) / (fStack_1c * fVar3);
            fStack_18 = fStack_1c * fStack_18;
            fStack_14 = fStack_1c * fStack_14;
          }
          (**(code **)(*piVar2 + 0x94))(0xbf800000);
        }
      }
      iVar4 = unaff_EBX[0x1c];
      uVar5 = uVar5 + 1;
    } while (uVar5 < *(uint *)(iVar4 + 0xbc));
  }
  return;
}


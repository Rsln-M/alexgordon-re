// rea decompile_all
// name: FUN_0041ed40
// address: 0x41ed40
// body: available
// range: 0x41ed40-0x41ef3e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041ed40(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int in_EAX;
  int iVar7;
  int iVar8;
  uint uVar9;
  float fStack_3c;
  float fStack_38;
  float fStack_2c;
  float fStack_28;
  float afStack_24 [3];
  float fStack_18;
  float fStack_10;
  
  if ((*(byte *)(*(int *)(in_EAX + 0xef4) + 0x1f0) & 1) == 0) {
    iVar7 = (**(code **)(**(int **)(*(int *)(in_EAX + 0xef4) + 4) + 0x3c))();
    fVar1 = *(float *)(in_EAX + 0xc);
    fVar2 = *(float *)(in_EAX + 0x1c4) + *(float *)(in_EAX + 0x10) + *(float *)(in_EAX + 0xf1c);
    (**(code **)(*(int *)**(undefined4 **)(iVar7 + 0x1c8) + 0x70))(&fStack_2c);
    (**(code **)(**(int **)(*(int *)(iVar7 + 0x1c8) + -4 + *(int *)(iVar7 + 0x1d0) * 4) + 0x70))
              (&fStack_28);
    uVar9 = 1;
    fVar3 = fStack_28 - fStack_38;
    fVar4 = fVar1 - fStack_3c;
    fVar5 = fStack_2c - fStack_3c;
    if (1 < *(int *)(iVar7 + 0x1d0) - 1U) {
      do {
        (**(code **)(**(int **)(*(int *)(iVar7 + 0x1c8) + uVar9 * 4) + 0x70))(afStack_24);
        if (fStack_3c <= afStack_24[0]) {
          if (0.001 < ABS(fVar5)) {
            iVar8 = *(int *)(*(int *)(iVar7 + 0x1c8) + uVar9 * 4);
            fStack_10 = fStack_28 - ((fStack_2c - afStack_24[0]) * fVar3) / fVar5;
            *(float *)(iVar8 + 0xc) =
                 afStack_24[0] - (*(float *)(iVar8 + 0x1c0) + *(float *)(iVar8 + 0x1c8) * 0.5);
            fVar6 = fStack_10 - (*(float *)(iVar8 + 0x1c4) + *(float *)(iVar8 + 0x1cc) * 0.5);
            goto LAB_0041ee99;
          }
        }
        else if (0.001 < ABS(fVar4)) {
          iVar8 = *(int *)(*(int *)(iVar7 + 0x1c8) + uVar9 * 4);
          fStack_18 = fVar2 - ((fVar1 - afStack_24[0]) * (fVar2 - fStack_38)) / fVar4;
          *(float *)(iVar8 + 0xc) =
               afStack_24[0] - (*(float *)(iVar8 + 0x1c0) + *(float *)(iVar8 + 0x1c8) * 0.5);
          fVar6 = fStack_18 - (*(float *)(iVar8 + 0x1c4) + *(float *)(iVar8 + 0x1cc) * 0.5);
LAB_0041ee99:
          *(float *)(iVar8 + 0x10) = fVar6;
          *(undefined4 *)(iVar8 + 0x1d0) = 0;
          *(undefined4 *)(iVar8 + 0x1d4) = 0;
          *(undefined1 *)(iVar8 + 0x1f2) = 1;
        }
        uVar9 = uVar9 + 1;
      } while (uVar9 < *(int *)(iVar7 + 0x1d0) - 1U);
    }
  }
  return;
}


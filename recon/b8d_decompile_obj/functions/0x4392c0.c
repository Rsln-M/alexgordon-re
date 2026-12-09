// rea decompile_all
// name: FUN_004392c0
// address: 0x4392c0
// body: available
// range: 0x4392c0-0x43942d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_004392c0(int param_1,int param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  undefined4 *in_EAX;
  int unaff_EBX;
  int iVar3;
  float10 fVar4;
  int local_8;
  
  *param_3 = 0.0;
  iVar3 = 0;
  local_8 = -1;
  if (0 < param_2) {
    do {
      if ((0.0 < *(float *)(param_1 + iVar3 * 4)) && (*param_3 < *(float *)(param_1 + iVar3 * 4))) {
        *param_3 = *(float *)(param_1 + iVar3 * 4);
        *in_EAX = *(undefined4 *)(unaff_EBX + iVar3 * 8);
        in_EAX[1] = *(undefined4 *)(unaff_EBX + 4 + iVar3 * 8);
        FUN_00439430(0x3f800000);
        local_8 = iVar3;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_2);
    if (local_8 != -1) {
      return true;
    }
  }
  iVar3 = 0;
  local_8 = -1;
  if (0 < param_2) {
    do {
      fVar1 = *(float *)(unaff_EBX + 4 + iVar3 * 8);
      fVar2 = *(float *)(unaff_EBX + iVar3 * 8);
      fVar4 = (float10)FUN_00403e30(fVar2 * fVar2 + fVar1 * fVar1);
      fVar1 = (float)fVar4;
      if (0.0 < fVar1) {
        *(float *)(unaff_EBX + iVar3 * 8) = (1.0 / fVar1) * *(float *)(unaff_EBX + iVar3 * 8);
        *(float *)(unaff_EBX + 4 + iVar3 * 8) =
             (1.0 / fVar1) * *(float *)(unaff_EBX + 4 + iVar3 * 8);
        *(float *)(param_1 + iVar3 * 4) = *(float *)(param_1 + iVar3 * 4) / fVar1;
      }
      if (((*param_3 < *(float *)(param_1 + iVar3 * 4)) || (local_8 == -1)) ||
         ((*(float *)(param_1 + iVar3 * 4) == *param_3 &&
          ((*(float *)(unaff_EBX + iVar3 * 8) != 0.0 &&
           (*(float *)(unaff_EBX + 4 + iVar3 * 8) != 0.0)))))) {
        *param_3 = *(float *)(param_1 + iVar3 * 4);
        *in_EAX = *(undefined4 *)(unaff_EBX + iVar3 * 8);
        in_EAX[1] = *(undefined4 *)(unaff_EBX + 4 + iVar3 * 8);
        local_8 = iVar3;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_2);
  }
  return local_8 != -1;
}


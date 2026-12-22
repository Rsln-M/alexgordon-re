// rea decompile_all
// name: FUN_00439cf0
// address: 0x439cf0
// body: available
// range: 0x439cf0-0x439ece inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439cf0(float *param_1,float param_2,int param_3,int param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *unaff_EBX;
  float *unaff_ESI;
  float *unaff_EDI;
  
  if (param_2 < 0.0) {
    FUN_00439590(param_2);
  }
  if ((param_1[1] * unaff_EBX[1] + *unaff_EBX * *param_1 <= 0.001) ||
     (*unaff_EDI * -*param_1 + unaff_EDI[1] * -param_1[1] <= 0.001)) {
    FUN_004394a0((*(float *)(param_3 + 0x220) + *(float *)(param_4 + 0x220)) * 0.5,
                 (*(float *)(param_3 + 0x224) + *(float *)(param_4 + 0x224)) * 0.5);
    if ((0.001 < *(float *)(param_3 + 0x21c)) && (0.001 < *(float *)(param_4 + 0x21c))) {
      fVar1 = *(float *)(param_4 + 0x21c);
      fVar3 = *(float *)(param_3 + 0x21c) + fVar1;
      fVar4 = 1.0 - *(float *)(param_3 + 0x21c) / fVar3;
      fVar2 = unaff_ESI[1];
      *unaff_EBX = *unaff_EBX + fVar4 * *unaff_ESI;
      unaff_EBX[1] = unaff_EBX[1] + fVar4 * fVar2;
      fVar2 = 1.0 - fVar1 / fVar3;
      fVar1 = unaff_ESI[1];
      *unaff_EDI = *unaff_EDI - fVar2 * *unaff_ESI;
      unaff_EDI[1] = unaff_EDI[1] - fVar2 * fVar1;
      return;
    }
    fVar1 = *unaff_ESI;
    *unaff_ESI = fVar1 * 0.5;
    unaff_ESI[1] = unaff_ESI[1] * 0.5;
    *unaff_EBX = fVar1 * 0.5 + *unaff_EBX;
    unaff_EBX[1] = unaff_ESI[1] + unaff_EBX[1];
    *unaff_EDI = *unaff_EDI - *unaff_ESI;
    unaff_EDI[1] = unaff_EDI[1] - unaff_ESI[1];
  }
  return;
}


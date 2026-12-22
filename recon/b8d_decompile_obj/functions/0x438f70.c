// rea decompile_all
// name: FUN_00438f70
// address: 0x438f70
// body: available
// range: 0x438f70-0x43912b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00438f70(int param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float *in_EAX;
  float *pfVar4;
  float *in_EDX;
  float *unaff_EBX;
  int iVar5;
  int iVar6;
  
  fVar1 = in_EAX[1];
  fVar2 = *in_EAX;
  iVar6 = 1;
  fVar3 = unaff_EBX[1] * fVar1 + *unaff_EBX * fVar2;
  *param_2 = fVar3;
  *in_EDX = fVar3;
  if (3 < param_1 + -1) {
    iVar5 = (param_1 - 5U >> 2) + 1;
    pfVar4 = unaff_EBX + 7;
    iVar6 = iVar5 * 4 + 1;
    do {
      fVar3 = pfVar4[-4] * fVar1 + pfVar4[-5] * fVar2;
      if (*in_EDX <= fVar3) {
        if (*param_2 < fVar3) {
          *param_2 = fVar3;
        }
      }
      else {
        *in_EDX = fVar3;
      }
      fVar3 = pfVar4[-2] * fVar1 + pfVar4[-3] * fVar2;
      if (*in_EDX <= fVar3) {
        if (*param_2 < fVar3) {
          *param_2 = fVar3;
        }
      }
      else {
        *in_EDX = fVar3;
      }
      fVar3 = *pfVar4 * fVar1 + pfVar4[-1] * fVar2;
      if (*in_EDX <= fVar3) {
        if (*param_2 < fVar3) {
          *param_2 = fVar3;
        }
      }
      else {
        *in_EDX = fVar3;
      }
      fVar3 = pfVar4[2] * fVar1 + pfVar4[1] * fVar2;
      if (*in_EDX <= fVar3) {
        if (*param_2 < fVar3) {
          *param_2 = fVar3;
        }
      }
      else {
        *in_EDX = fVar3;
      }
      pfVar4 = pfVar4 + 8;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  for (; iVar6 < param_1; iVar6 = iVar6 + 1) {
    fVar3 = unaff_EBX[iVar6 * 2 + 1] * fVar1 + unaff_EBX[iVar6 * 2] * fVar2;
    if (*in_EDX <= fVar3) {
      if (*param_2 < fVar3) {
        *param_2 = fVar3;
      }
    }
    else {
      *in_EDX = fVar3;
    }
  }
  return;
}


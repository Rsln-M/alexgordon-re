// rea decompile_all
// name: FUN_00439bc0
// address: 0x439bc0
// body: available
// range: 0x439bc0-0x439ced inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439bc0(undefined4 param_1,float param_2,float *param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  char cVar3;
  int *in_ECX;
  int unaff_EBX;
  float *unaff_ESI;
  float *unaff_EDI;
  
  cVar3 = (**(code **)(*in_ECX + 0x90))();
  if (cVar3 == '\0') {
    if (param_2 < 0.0) {
      FUN_00439540(param_2);
    }
    FUN_004394a0(*(undefined4 *)(unaff_EBX + 0x220),*(undefined4 *)(unaff_EBX + 0x224));
    *unaff_ESI = *param_3 + *unaff_ESI;
    unaff_ESI[1] = param_3[1] + unaff_ESI[1];
    return;
  }
  *unaff_EDI = *unaff_EDI + *param_4;
  unaff_EDI[1] = param_4[1] + unaff_EDI[1];
  if (0.0 <= param_2) {
    fVar1 = param_3[1];
    *unaff_EDI = *unaff_EDI + *param_3 * param_2;
    unaff_EDI[1] = unaff_EDI[1] + param_2 * fVar1;
  }
  else {
    FUN_00439540(param_2);
  }
  fVar1 = unaff_ESI[1];
  fVar2 = *unaff_ESI;
  FUN_004394a0(*(undefined4 *)(unaff_EBX + 0x220),*(undefined4 *)(unaff_EBX + 0x224));
  *unaff_ESI = *unaff_ESI + fVar2;
  unaff_ESI[1] = unaff_ESI[1] + fVar1;
  return;
}


// rea decompile_all
// name: FUN_0042b590
// address: 0x42b590
// body: available
// range: 0x42b590-0x42b66a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042b590(float param_1,undefined1 param_2,float param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float *in_EAX;
  float in_ECX;
  float in_EDX;
  float *unaff_ESI;
  float10 fVar3;
  
  unaff_ESI[5] = *in_EAX;
  unaff_ESI[6] = in_EAX[1];
  unaff_ESI[10] = param_4;
  unaff_ESI[0xb] = in_ECX;
  unaff_ESI[3] = param_1;
  unaff_ESI[0xe] = in_EDX;
  fVar2 = 0.0;
  unaff_ESI[4] = 0.0;
  unaff_ESI[7] = 0.0;
  unaff_ESI[8] = 0.0;
  fVar1 = unaff_ESI[10];
  unaff_ESI[0xd] = param_3;
  if (fVar1 == 0.0) {
    *unaff_ESI = 0.0;
  }
  else {
    fVar2 = (float)*(int *)((int)fVar1 + 0x28);
    *unaff_ESI = (float)*(int *)((int)fVar1 + 0x24);
  }
  unaff_ESI[1] = fVar2;
  fVar1 = *unaff_ESI * param_3;
  *unaff_ESI = fVar1;
  param_3 = unaff_ESI[1] * param_3;
  unaff_ESI[1] = param_3;
  fVar3 = (float10)FUN_00403e30(param_3 * param_3 + fVar1 * fVar1);
  unaff_ESI[2] = (float)fVar3;
  *(undefined1 *)(unaff_ESI + 0xc) = param_2;
  DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
  unaff_ESI[9] = (float)(DAT_00628aec >> 0x10 & 0x7fff) * 6.2831855 * 3.0517578e-05;
  return;
}


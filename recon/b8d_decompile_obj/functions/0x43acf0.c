// rea decompile_all
// name: FUN_0043acf0
// address: 0x43acf0
// body: available
// range: 0x43acf0-0x43ae4f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043acf0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined4 *in_EAX;
  undefined4 *in_ECX;
  float *in_EDX;
  float *unaff_ESI;
  float local_8;
  
  in_ECX[0xc] = param_1;
  in_ECX[4] = *unaff_ESI;
  in_ECX[5] = unaff_ESI[1];
  in_ECX[6] = *in_EAX;
  in_ECX[7] = in_EAX[1];
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[2] = *in_EDX - (float)in_ECX[4];
  in_ECX[3] = in_EDX[1] - (float)in_ECX[5];
  fVar1 = *unaff_ESI;
  fVar2 = *in_EDX;
  fVar3 = (float)in_ECX[6];
  if (fVar2 <= fVar1) {
    fVar4 = *in_EDX;
    in_ECX[8] = fVar4 + 0.0;
    fVar1 = fVar4 + 0.0 + (fVar1 - fVar2);
    in_ECX[10] = fVar1;
  }
  else {
    fVar4 = *unaff_ESI;
    in_ECX[8] = fVar4 + 0.0;
    fVar1 = fVar4 + 0.0 + (fVar2 - fVar1);
    in_ECX[10] = fVar1;
  }
  if (fVar3 <= 0.0) {
    in_ECX[8] = fVar3 + (float)in_ECX[8];
  }
  else {
    in_ECX[10] = fVar3 + fVar1;
  }
  fVar1 = unaff_ESI[1];
  fVar2 = in_EDX[1];
  if (fVar2 <= fVar1) {
    local_8 = (float)in_ECX[7];
    fVar2 = in_EDX[1];
    fVar3 = in_EDX[1];
    in_ECX[9] = fVar3 + 0.0;
    fVar1 = fVar3 + 0.0 + (fVar1 - fVar2);
  }
  else {
    local_8 = (float)in_ECX[7];
    fVar1 = unaff_ESI[1];
    fVar3 = unaff_ESI[1];
    in_ECX[9] = fVar3 + 0.0;
    fVar1 = fVar3 + 0.0 + (fVar2 - fVar1);
  }
  in_ECX[0xb] = fVar1;
  if (local_8 <= 0.0) {
    in_ECX[9] = local_8 + (float)in_ECX[9];
  }
  else {
    in_ECX[0xb] = fVar1 + local_8;
  }
  in_ECX[0xd] = param_2;
  *(undefined1 *)((int)in_ECX + 0x39) = param_4;
  *(undefined1 *)(in_ECX + 0xe) = param_3;
  return;
}


// rea decompile_all
// name: FUN_00439600
// address: 0x439600
// body: available
// range: 0x439600-0x439774 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439600(undefined4 param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  undefined4 *in_EAX;
  undefined4 *in_ECX;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  unaff_ESI[0x18] = param_1;
  unaff_ESI[0x10] = *in_ECX;
  unaff_ESI[0x11] = in_ECX[1];
  unaff_ESI[0x12] = *in_EAX;
  unaff_ESI[0x13] = in_EAX[1];
  (**(code **)(*unaff_EDI + 0x74))(&local_28);
  *unaff_ESI = uStack_2c;
  unaff_ESI[1] = local_28;
  unaff_ESI[2] = uStack_24;
  unaff_ESI[3] = uStack_20;
  unaff_ESI[4] = uStack_1c;
  unaff_ESI[5] = uStack_18;
  unaff_ESI[6] = uStack_14;
  unaff_ESI[7] = uStack_10;
  unaff_ESI[10] = unaff_ESI[2];
  unaff_ESI[0xb] = unaff_ESI[3];
  unaff_ESI[8] = unaff_ESI[10];
  unaff_ESI[9] = unaff_ESI[0xb];
  unaff_ESI[0xc] = unaff_ESI[4];
  unaff_ESI[0xd] = unaff_ESI[5];
  unaff_ESI[0xe] = unaff_ESI[0xc];
  unaff_ESI[0xf] = unaff_ESI[0xd];
  unaff_ESI[9] = (float)unaff_ESI[9] - 8.0;
  unaff_ESI[0xf] = (float)unaff_ESI[0xf] - 8.0;
  fVar1 = (float)unaff_ESI[0x12];
  fVar2 = (float)unaff_EDI[0x72];
  fVar3 = (float)unaff_EDI[0x70];
  unaff_ESI[0x14] = fVar3 + (float)unaff_ESI[0x10];
  fVar2 = fVar3 + (float)unaff_ESI[0x10] + fVar2;
  unaff_ESI[0x16] = fVar2;
  if (fVar1 <= 0.0) {
    unaff_ESI[0x14] = (float)unaff_ESI[0x14] + fVar1;
  }
  else {
    unaff_ESI[0x16] = fVar1 + fVar2;
  }
  fVar1 = (float)unaff_ESI[0x13];
  fVar2 = (float)unaff_EDI[0x73];
  fVar3 = (float)unaff_EDI[0x71];
  unaff_ESI[0x15] = fVar3 + (float)unaff_ESI[0x11];
  fVar2 = fVar3 + (float)unaff_ESI[0x11] + fVar2;
  unaff_ESI[0x17] = fVar2;
  if (0.0 < fVar1) {
    unaff_ESI[0x17] = fVar2 + fVar1;
    *(short *)(unaff_ESI + 0x19) = (short)unaff_EDI[0x86];
    return;
  }
  unaff_ESI[0x15] = fVar1 + (float)unaff_ESI[0x15];
  *(short *)(unaff_ESI + 0x19) = (short)unaff_EDI[0x86];
  return;
}


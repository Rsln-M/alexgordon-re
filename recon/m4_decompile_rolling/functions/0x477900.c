// rea decompile_all
// name: FUN_00477900
// address: 0x477900
// body: available
// range: 0x477900-0x4779d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00477900(void)

{
  float fVar1;
  float fVar2;
  int in_EAX;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  fVar1 = *(float *)(in_EAX + 0x1c0) + *(float *)(in_EAX + 0xc);
  fVar2 = *(float *)(in_EAX + 0x1c4) + *(float *)(in_EAX + 0x10) + *(float *)(in_EAX + 0x1cc);
  *(undefined4 *)(in_EAX + 0x29c) = 1;
  *(float *)(in_EAX + 0x2a0) = fVar1;
  *(float *)(in_EAX + 0x2a4) = fVar2;
  *(float *)(in_EAX + 0x2a8) = (*(float *)(in_EAX + 0x1c8) + fVar1) - fVar1;
  *(float *)(in_EAX + 0x2ac) = fVar2 - fVar2;
  *(undefined4 *)(in_EAX + 0x2b0) = local_18;
  *(undefined4 *)(in_EAX + 0x2b4) = local_14;
  *(undefined4 *)(in_EAX + 0x2b8) = local_10;
  *(undefined4 *)(in_EAX + 700) = local_c;
  *(undefined4 *)(in_EAX + 0x2c0) = local_8;
  *(undefined4 *)(in_EAX + 0x2c4) = local_4;
  FUN_00432280();
  return;
}


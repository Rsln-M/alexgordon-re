// rea decompile_all
// name: FUN_0041c590
// address: 0x41c590
// body: available
// range: 0x41c590-0x41c6f5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041c590(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int in_EAX;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  if (*(char *)(in_EAX + 0x560) == '\0') {
    fVar1 = *(float *)(in_EAX + 0x1c0) + *(float *)(in_EAX + 0xc);
    fVar2 = *(float *)(in_EAX + 0x1c4) + *(float *)(in_EAX + 0x10) + *(float *)(in_EAX + 0x1cc);
    fVar3 = (*(float *)(in_EAX + 0x1c8) + fVar1) - fVar1;
    if (*(char *)(in_EAX + 0x553) != '\0') {
      *(undefined4 *)(in_EAX + 0x5bc) = 1;
      *(float *)(in_EAX + 0x5c0) = fVar1;
      *(float *)(in_EAX + 0x5c4) = fVar2;
      *(float *)(in_EAX + 0x5c8) = fVar3;
      *(float *)(in_EAX + 0x5cc) = fVar2 - fVar2;
      *(undefined4 *)(in_EAX + 0x5d0) = local_18;
      *(undefined4 *)(in_EAX + 0x5d4) = local_14;
      *(undefined4 *)(in_EAX + 0x5d8) = local_10;
      *(undefined4 *)(in_EAX + 0x5dc) = local_c;
      *(undefined4 *)(in_EAX + 0x5e0) = local_8;
      *(undefined4 *)(in_EAX + 0x5e4) = local_4;
      FUN_00432280();
      return;
    }
    *(undefined4 *)(in_EAX + 0x6c4) = 1;
    *(float *)(in_EAX + 0x6c8) = fVar1;
    *(float *)(in_EAX + 0x6cc) = fVar2;
    *(float *)(in_EAX + 0x6d0) = fVar3;
    *(float *)(in_EAX + 0x6d4) = fVar2 - fVar2;
    *(undefined4 *)(in_EAX + 0x6d8) = local_18;
    *(undefined4 *)(in_EAX + 0x6dc) = local_14;
    *(undefined4 *)(in_EAX + 0x6e0) = local_10;
    *(undefined4 *)(in_EAX + 0x6e4) = local_c;
    *(undefined4 *)(in_EAX + 0x6e8) = local_8;
    *(undefined4 *)(in_EAX + 0x6ec) = local_4;
    FUN_00432280();
  }
  return;
}


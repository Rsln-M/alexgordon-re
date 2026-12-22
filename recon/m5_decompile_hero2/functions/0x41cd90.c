// rea decompile_all
// name: FUN_0041cd90
// address: 0x41cd90
// body: available
// range: 0x41cd90-0x41cde7 inclusive
// range: 0x41cdf0-0x41ce4f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041cd90(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int in_ECX;
  int iVar5;
  undefined4 *puVar6;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_10;
  undefined4 local_c;
  
  fVar1 = *(float *)(in_ECX + 0x1c0);
  fVar2 = *(float *)(in_ECX + 0xc);
  fVar3 = *(float *)(in_ECX + 0x1c8);
  fVar4 = *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10);
  if (((*(byte *)(*(int *)(in_ECX + 0x70) + 0x178) & 1) == 0) || (32.0 <= fVar4)) {
    puVar6 = (undefined4 *)(in_ECX + 0x9ec);
    iVar5 = 2;
    do {
      puVar6[-4] = 5;
      puVar6[-3] = fVar3 * 0.5 + fVar1 + fVar2;
      puVar6[-2] = fVar4;
      puVar6[-1] = local_20;
      *puVar6 = local_1c;
      puVar6[1] = 0x3f800000;
      puVar6[2] = 0x3f800000;
      puVar6[3] = local_10;
      puVar6[4] = local_c;
      puVar6[5] = 0x41000000;
      puVar6[6] = 0;
      FUN_00432280();
      puVar6 = puVar6 + 0x42;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}


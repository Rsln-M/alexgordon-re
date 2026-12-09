// rea decompile_all
// name: FUN_00456f60
// address: 0x456f60
// body: available
// range: 0x456f60-0x457073 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00456f60(void)

{
  int in_ECX;
  int iVar1;
  float10 fVar2;
  undefined4 local_20;
  undefined4 local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  
  FUN_00406380();
  iVar1 = 5;
  do {
    FUN_004571e0();
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  local_1c = (float)*(int *)(in_ECX + 0x2c4);
  if (*(int *)(in_ECX + 0x2c4) < 0) {
    local_1c = local_1c + 4.2949673e+09;
  }
  local_1c = local_1c / 1000.0;
  fVar2 = (float10)FUN_005dedd0();
  iVar1 = (int)ROUND(((float)fVar2 + 1.0) * 0.5 * 255.0 + 0.0);
  local_1c._0_1_ = (undefined1)iVar1;
  local_18 = *(float *)(in_ECX + 0x1c) * 2.0;
  local_20 = 0;
  local_10 = *(float *)(in_ECX + 0x14) * 2.0;
  local_c = *(float *)(in_ECX + 0x18) * 2.0;
  local_1c = (float)CONCAT13(0xff,(int3)CONCAT31(CONCAT21((short)iVar1,(undefined1)local_1c),
                                                 (undefined1)local_1c));
  local_14 = local_18;
  FUN_004035a0(in_ECX + 0xc,0,*(int *)(in_ECX + 0x28) + 0x1c0,&local_1c,&local_20);
  return;
}


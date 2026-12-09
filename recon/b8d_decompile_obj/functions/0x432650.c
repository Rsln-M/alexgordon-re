// rea decompile_all
// name: FUN_00432650
// address: 0x432650
// body: available
// range: 0x432650-0x432776 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432650(int param_1,ushort *param_2,ushort *param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  float fVar1;
  int iVar2;
  int iVar3;
  undefined4 in_ECX;
  float10 fVar4;
  
  *(ushort **)(param_2 + 0x16) = param_3;
  *param_2 = *param_3;
  *(undefined4 *)(param_2 + 0x12) = in_ECX;
  if (*(int *)(param_1 + 0xa0) < 1) {
    iVar3 = 0;
  }
  else {
    iVar3 = thunk_FUN_004f00a0();
    iVar3 = iVar3 % *(int *)(param_1 + 0xa0);
  }
  iVar2 = *(int *)(param_1 + 0x9c);
  *(undefined4 *)(param_2 + 0xc) = param_4;
  *(undefined4 *)(param_2 + 0xe) = param_5;
  *(int *)(param_2 + 0x14) = iVar2 + iVar3;
  *(undefined4 *)(param_2 + 0x10) = param_6;
  FUN_00432890();
  if (*(int *)(param_1 + 0x44) == 6) {
    if ((*param_3 & 0x20) == 0) {
      FUN_00432780();
      iVar3 = thunk_FUN_004f00a0();
      fVar1 = *(float *)(param_1 + 0x100) * ((float)(iVar3 % 10000) / 10000.0) +
              *(float *)(param_1 + 0xfc);
    }
    else {
      fVar4 = (float10)FUN_00432780();
      fVar1 = (float)fVar4;
    }
  }
  else {
    FUN_00432890();
    iVar3 = thunk_FUN_004f00a0();
    fVar1 = *(float *)(param_1 + 0x100) * ((float)(iVar3 % 10000) / 10000.0) +
            *(float *)(param_1 + 0xfc);
  }
  *(float *)(param_2 + 10) = fVar1;
  if (fVar1 != 0.0) {
    *param_2 = *param_2 | 8;
  }
  return;
}


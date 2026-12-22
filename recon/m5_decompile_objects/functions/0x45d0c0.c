// rea decompile_all
// name: FUN_0045d0c0
// address: 0x45d0c0
// body: available
// range: 0x45d0c0-0x45d139 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045d0c0(byte param_1,undefined4 *param_2)

{
  int iVar1;
  int unaff_EBX;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  *(byte *)(unaff_EBX + 0x244) = param_1;
  *(uint *)(unaff_EBX + 0x248) =
       (uint)param_1 * 0x104 + 0x9c + *(int *)(*(int *)(unaff_EBX + 0x70) + 0x170);
  puVar2 = (undefined4 *)
           ((uint)param_1 * 0x104 + 0x120 + *(int *)(*(int *)(unaff_EBX + 0x70) + 0x170));
  puVar3 = (undefined4 *)(unaff_EBX + 0x228);
  for (iVar1 = 7; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  FUN_0040e940(unaff_EBX);
  FUN_0040e840(unaff_EBX,1,1);
  *(undefined4 *)(unaff_EBX + 0x1d0) = *param_2;
  *(undefined4 *)(unaff_EBX + 0x1d4) = param_2[1];
  return;
}


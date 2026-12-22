// rea decompile_all
// name: FUN_00459230
// address: 0x459230
// body: available
// range: 0x459230-0x4592a9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00459230(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int unaff_EBX;
  int unaff_ESI;
  undefined1 auStack_e [10];
  
  iVar1 = FUN_004282e0(unaff_EBX,"o_checkpoint");
  if (iVar1 == 0) {
    iVar1 = FUN_005c324a(0x100);
    if (iVar1 == 0) {
      piVar2 = (int *)0x0;
    }
    else {
      piVar2 = (int *)FUN_00459100();
    }
    (**(code **)(*piVar2 + 4))("o_checkpoint","DATA\\OBJECTS\\CHECKPOINT\\checkpoint.ini");
    iVar1 = **(int **)(unaff_EBX + 4);
    iVar3 = FUN_00428060(iVar1,*(undefined4 *)(iVar1 + 4),auStack_e + -6);
    FUN_004280a0();
    *(int *)(iVar1 + 4) = iVar3;
    **(int **)(iVar3 + 4) = iVar3;
    iVar1 = unaff_ESI;
  }
  return iVar1;
}


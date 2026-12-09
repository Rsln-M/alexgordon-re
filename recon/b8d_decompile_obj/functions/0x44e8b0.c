// rea decompile_all
// name: FUN_0044e8b0
// address: 0x44e8b0
// body: available
// range: 0x44e8b0-0x44e96b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044e8b0(void)

{
  int in_EAX;
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  iVar1 = FUN_00441300();
  if ((iVar1 != 0) && (*(int *)(in_EAX + 0x2b4) != iVar1)) {
    *(int *)(in_EAX + 0x2b4) = iVar1;
    FUN_004100c0(0 < iVar1);
  }
  if ((*(short *)(in_EAX + 0x228) == 0) ||
     ((iVar1 = *(int *)(in_EAX + 0x2d8), *(int *)(iVar1 + 0xd4) == 0 &&
      (*(int *)(iVar1 + 0xb8) == 0)))) {
    uVar3 = 0;
    uVar2 = 1;
    *(undefined4 *)(in_EAX + 0x250) = 3;
    FUN_0044a710(1,0);
    FUN_0040e840(in_EAX,uVar2,uVar3);
    *(undefined4 *)(in_EAX + 0x2b0) = 0;
    *(undefined1 *)(in_EAX + 0x2cc) = 1;
    return;
  }
  *(undefined4 *)(in_EAX + 0x250) = 5;
  if (*(int *)(iVar1 + 0xd4) == 0) {
    FUN_0040e840(in_EAX,1,0);
    return;
  }
  FUN_0040e840(in_EAX,1,0);
  return;
}


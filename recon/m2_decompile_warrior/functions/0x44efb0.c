// rea decompile_all
// name: FUN_0044efb0
// address: 0x44efb0
// body: available
// range: 0x44efb0-0x44f078 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x44f074 to 0x44e840 FUN_0044e840 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044efb0(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  int unaff_ESI;
  
  if (*(short *)(unaff_ESI + 0x228) != 0) {
    iVar4 = FUN_0044b2b0();
    *(uint *)(unaff_ESI + 0x2c8) = (uint)(iVar4 != 1);
    if ((iVar4 != 1) == 1) {
      uVar2 = 0x3f800000;
    }
    else {
      uVar2 = 0xbf800000;
    }
    if (*(int *)(unaff_ESI + 0x250) == 5) {
      uVar1 = *(undefined4 *)(*(int *)(unaff_ESI + 0x2d8) + 0x254);
    }
    else {
      uVar1 = *(undefined4 *)(*(int *)(unaff_ESI + 0x2d8) + 0x244);
    }
    cVar3 = FUN_00441380(uVar2,uVar1);
    if (cVar3 != '\0') {
      *(uint *)(unaff_ESI + 0x2c8) = (uint)(*(int *)(unaff_ESI + 0x2c8) != 1);
    }
    iVar4 = (uint)(*(int *)(unaff_ESI + 0x2c8) == 1) * 2 + -1;
    if ((iVar4 != 0) && (*(int *)(unaff_ESI + 0x2b4) != iVar4)) {
      *(int *)(unaff_ESI + 0x2b4) = iVar4;
      FUN_004100c0(CONCAT31((int3)((uint)iVar4 >> 8),0 < iVar4));
    }
  }
  FUN_0044e840();
  return;
}


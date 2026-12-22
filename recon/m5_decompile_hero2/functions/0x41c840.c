// rea decompile_all
// name: FUN_0041c840
// address: 0x41c840
// body: available
// range: 0x41c840-0x41ca05 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041c840(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int unaff_EDI;
  
  iVar1 = *(int *)(*(int *)(unaff_EDI + 0x70) + 0x174);
  iVar2 = *(int *)(iVar1 + 0xc);
  iVar3 = 0;
  if (0 < iVar2) {
    pbVar4 = (byte *)(*(int *)(iVar1 + 0x10) + 0x38);
    do {
      if ((*pbVar4 & 1) == 0) break;
      iVar3 = iVar3 + 1;
      pbVar4 = pbVar4 + 0x108;
    } while (iVar3 < iVar2);
  }
  FUN_00432100(0x42200000,DAT_0062b838,500,300,0);
  iVar1 = *(int *)(*(int *)(unaff_EDI + 0x70) + 0x174);
  iVar2 = *(int *)(iVar1 + 0xc);
  iVar3 = 0;
  if (0 < iVar2) {
    pbVar4 = (byte *)(*(int *)(iVar1 + 0x10) + 0x38);
    do {
      if ((*pbVar4 & 1) == 0) break;
      iVar3 = iVar3 + 1;
      pbVar4 = pbVar4 + 0x108;
    } while (iVar3 < iVar2);
  }
  FUN_00432100(0x42480000,DAT_0062b83c,500,300,0);
  FUN_004086f0("HERO_WATER_DROP",0x3f800000);
  return;
}


// rea decompile_all
// name: FUN_004779e0
// address: 0x4779e0
// body: available
// range: 0x4779e0-0x477a69 inclusive
// range: 0x477a70-0x477b26 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004779e0(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int in_EAX;
  int iVar4;
  byte *pbVar5;
  undefined4 uVar6;
  
  bVar1 = *(byte *)(*(int *)(*(int *)(in_EAX + 0x70) + 0x170) + 0x141a);
  if (bVar1 != 0) {
    if (bVar1 < 3) {
      uVar6 = DAT_0062b8e0;
      goto LAB_00477a53;
    }
    if (bVar1 == 3) {
      uVar6 = DAT_0062b8ec;
      goto LAB_00477a53;
    }
  }
  uVar6 = DAT_0062b8d4;
LAB_00477a53:
  iVar2 = *(int *)(*(int *)(in_EAX + 0x70) + 0x174);
  iVar3 = *(int *)(iVar2 + 0xc);
  iVar4 = 0;
  if (0 < iVar3) {
    pbVar5 = (byte *)(*(int *)(iVar2 + 0x10) + 0x38);
    do {
      if ((*pbVar5 & 1) == 0) break;
      iVar4 = iVar4 + 1;
      pbVar5 = pbVar5 + 0x108;
    } while (iVar4 < iVar3);
  }
  FUN_00432100(0x41200000,uVar6,500,0xfa,0);
  return;
}


// rea decompile_all
// name: FUN_004283b0
// address: 0x4283b0
// body: available
// range: 0x4283b0-0x428431 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004283b0(void)

{
  uint in_EAX;
  undefined4 uVar1;
  byte *in_ECX;
  byte *in_EDX;
  int iVar2;
  
  for (; 3 < in_EAX; in_EAX = in_EAX - 4) {
    if (*(int *)in_EDX != *(int *)in_ECX) goto LAB_004283cf;
    in_ECX = in_ECX + 4;
    in_EDX = in_EDX + 4;
  }
  if (in_EAX == 0) {
LAB_0042842d:
    uVar1 = 0;
  }
  else {
LAB_004283cf:
    iVar2 = (uint)*in_EDX - (uint)*in_ECX;
    if (iVar2 == 0) {
      if (in_EAX == 1) goto LAB_0042842d;
      iVar2 = (uint)in_EDX[1] - (uint)in_ECX[1];
      if (iVar2 == 0) {
        if (in_EAX == 2) goto LAB_0042842d;
        iVar2 = (uint)in_EDX[2] - (uint)in_ECX[2];
        if (iVar2 == 0) {
          if ((in_EAX == 3) || (iVar2 = (uint)in_EDX[3] - (uint)in_ECX[3], iVar2 == 0))
          goto LAB_0042842d;
        }
      }
    }
    uVar1 = 1;
    if (iVar2 < 1) {
      return 0xffffffff;
    }
  }
  return uVar1;
}


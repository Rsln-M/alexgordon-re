// rea decompile_all
// name: FUN_004569a0
// address: 0x4569a0
// body: available
// range: 0x4569a0-0x456a51 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004569a0(void)

{
  undefined4 *in_EAX;
  uint uVar1;
  int iVar2;
  
  FUN_00428ec0();
  in_EAX[0x74] = 0;
  in_EAX[0x75] = 0;
  *(undefined2 *)(in_EAX + 0x1b) = 0;
  *(undefined2 *)(in_EAX + 0x78) = 0;
  *(undefined2 *)((int)in_EAX + 0x1e2) = 0;
  *in_EAX = cBubble::vftable;
  iVar2 = 4;
  do {
    FUN_00457080();
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  *(undefined2 *)(in_EAX + 0x1b) = 0x400;
  in_EAX[0x74] = 0;
  in_EAX[0x75] = 0;
  DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
  uVar1 = DAT_00628aec >> 0x10;
  in_EAX[0xb3] = 0;
  in_EAX[0xb4] = 2000;
  in_EAX[0xac] = (float)(uVar1 & 0x7fff) * 6.2831855 * 3.0517578e-05;
  return;
}


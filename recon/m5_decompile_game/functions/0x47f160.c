// rea decompile_all
// name: FUN_0047f160
// address: 0x47f160
// body: available
// range: 0x47f160-0x47f23a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047f160(void)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  
  iVar1 = DAT_0062f228;
  DAT_0062f22c = DAT_0062f228;
  if ((DAT_0062f228 < 1) && (5 < DAT_0062f228)) {
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    uVar2 = (int)((DAT_00628aec >> 0x10 & 0x7fffU) * 4) >> 0xf;
  }
  else {
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    uVar2 = ((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 3) >> 0xf) + DAT_0062f228 & 0x80000003;
    if ((int)uVar2 < 0) {
      uVar2 = (uVar2 - 1 | 0xfffffffc) + 1;
    }
  }
  bVar3 = DAT_0062f228 != -1;
  DAT_0062f228 = uVar2 + 1;
  if (bVar3) {
    (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 0x30))(iVar1,1,0x47ae147b,0x3f747ae1);
  }
  (**(code **)(**(int **)(DAT_0062f224 + 0x374) + 0x2c))(DAT_0062f228,0,0x47ae147b,0x3f747ae1,0);
  return;
}


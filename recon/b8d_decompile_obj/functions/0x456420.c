// rea decompile_all
// name: FUN_00456420
// address: 0x456420
// body: available
// range: 0x456420-0x456529 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00456420(int param_1)

{
  short sVar1;
  int in_ECX;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  sVar1 = *(short *)(*(int *)(param_1 + 0x2c) + 4);
  if (((sVar1 == 0x3e9) || (*(short *)(param_1 + 0x6c) == 0x80)) ||
     (*(short *)(param_1 + 0x6c) == 0x10)) {
    if (sVar1 == 0x3e9) {
      local_18 = 0;
      local_14 = 0xbfd9999a;
      local_10 = 0;
      local_c = 0xbf800000;
      FUN_0041bed0();
    }
    local_10 = 0x40000000;
    local_c = 0x40a00000;
    local_18 = 0x3f800000;
    local_14 = 0x40400000;
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    FUN_0045d350(in_ECX + 0xc,*(undefined4 *)(in_ECX + 0x70),&local_18,&local_10,param_1,
                 *(undefined4 *)(in_ECX + 0x28),0,0x40490fdb);
    FUN_004086f0(&DAT_005fe878,0x3f800000);
    *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
  }
  return;
}


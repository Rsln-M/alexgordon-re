// rea decompile_all
// name: FUN_0042b000
// address: 0x42b000
// body: available
// range: 0x42b000-0x42b1c6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042b000(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  uint in_EAX;
  uint uVar1;
  uint in_ECX;
  uint in_EDX;
  uint uVar2;
  uint *unaff_EDI;
  
  unaff_EDI[0xb] = in_ECX;
  unaff_EDI[8] = in_EDX;
  *unaff_EDI = in_EAX;
  uVar1 = thunk_FUN_005c324a(-(uint)((int)((ulonglong)in_EAX * 0x3c >> 0x20) != 0) |
                             (uint)((ulonglong)in_EAX * 0x3c));
  unaff_EDI[1] = uVar1;
  FUN_0042b2d0();
  unaff_EDI[4] = (uint)(unaff_EDI + 5);
  DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
  uVar1 = DAT_00628aec >> 0x10;
  uVar2 = 0;
  if (*unaff_EDI != 0) {
    do {
      DAT_00628aec = (((DAT_00628aec * 0x343fd + 0x269ec3) * 0x343fd + 0x269ec3) * 0x343fd +
                     0x269ec3) * 0x343fd + 0x269ec3;
      FUN_0042b590((float)(uVar1 & 0x7fff) * 6.2831855 * 3.0517578e-05,param_2,param_3,*param_4);
      uVar2 = uVar2 + 1;
    } while (uVar2 < *unaff_EDI);
  }
  DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
  unaff_EDI[9] = (uint)((((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 5000) >> 0xf) + 5000) * 100) /
                 1000;
  unaff_EDI[10] = 0;
  FUN_0042b1d0();
  return;
}


// rea decompile_all
// name: FUN_0042ba60
// address: 0x42ba60
// body: available
// range: 0x42ba60-0x42bc54 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042ba60(void)

{
  float fVar1;
  int iVar2;
  uint extraout_EDX;
  short *unaff_EBX;
  float *unaff_ESI;
  undefined4 unaff_EDI;
  float10 fVar3;
  undefined1 local_50 [76];
  
  if (unaff_ESI[10] != 0.0) {
    FUN_004eb350();
    FUN_004eb440(unaff_ESI[0xd],unaff_ESI[0xd]);
    FUN_004eb400(3.1415927 - unaff_ESI[3]);
    FUN_004d2840();
    FUN_004af570(0xff,*(undefined1 *)(unaff_ESI + 0xc));
    FUN_004d2810();
    FUN_004d36e0(unaff_EDI,local_50,(float)(int)*unaff_EBX + *unaff_ESI * 0.5 + unaff_ESI[5],
                 (float)(int)unaff_EBX[1] + unaff_ESI[6] + unaff_ESI[1] * 0.5);
    fVar1 = ABS(unaff_ESI[3] - 3.1415927) - 2.5132742;
    if (((0.0 < fVar1) && (fVar1 < 0.62831855)) &&
       (fVar3 = (float10)FUN_005dedd0((fVar1 * 3.1415927) / 0.62831855),
       iVar2 = (uint)*(byte *)(unaff_ESI + 0xc) * (int)ROUND((float)fVar3 * 255.0),
       (char)((iVar2 >> 0x1f & 0xffU) + iVar2 >> 8) != '\0')) {
      FUN_004d2840();
      FUN_004af570(0xff,extraout_EDX & 0xff);
      FUN_004d2810();
      FUN_004d36e0(unaff_EDI,local_50,(float)(int)*unaff_EBX + *unaff_ESI * 0.5 + unaff_ESI[5],
                   (float)(int)unaff_EBX[1] + unaff_ESI[6] + unaff_ESI[1] * 0.5);
      return;
    }
  }
  return;
}


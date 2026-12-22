// rea decompile_all
// name: FUN_00460b70
// address: 0x460b70
// body: available
// range: 0x460b70-0x460bcc inclusive
// range: 0x460bd0-0x460f04 inclusive
// range: 0x460f10-0x460fd8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00460b70(void)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  int unaff_EDI;
  
  if (*(ushort *)(unaff_EDI + 0x270) != 0) {
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    iVar5 = *(int *)(unaff_EDI + 0x264);
    iVar3 = 0;
    iVar1 = (int)((DAT_00628aec >> 0x10 & 0x7fffU) * (uint)*(ushort *)(unaff_EDI + 0x270)) >> 0xf;
    if (0 < iVar5) {
      psVar4 = *(short **)(unaff_EDI + 0x274);
      do {
        if (*psVar4 != 0) {
          if (iVar1 < 1) break;
          iVar1 = iVar1 + -1;
        }
        iVar3 = iVar3 + 1;
        psVar4 = psVar4 + 1;
      } while (iVar3 < iVar5);
    }
    iVar1 = 0;
    pcVar2 = (char *)(*(int *)(unaff_EDI + 0x26c) + iVar3);
    if (0 < *(int *)(unaff_EDI + 0x268)) {
      do {
        if (*pcVar2 != '\0') {
          *pcVar2 = '\0';
          break;
        }
        iVar1 = iVar1 + 1;
        pcVar2 = pcVar2 + iVar5;
      } while (iVar1 < *(int *)(unaff_EDI + 0x268));
    }
    *(undefined1 *)
     ((*(int *)(unaff_EDI + 0x238) * iVar1 + iVar3) * 0x74 + 0x71 + *(int *)(unaff_EDI + 0x244)) = 1
    ;
    psVar4 = (short *)(*(int *)(unaff_EDI + 0x274) + iVar3 * 2);
    *psVar4 = *psVar4 + -1;
    if (*(short *)(*(int *)(unaff_EDI + 0x274) + iVar3 * 2) == 0) {
      *(short *)(unaff_EDI + 0x270) = *(short *)(unaff_EDI + 0x270) + -1;
    }
    iVar5 = unaff_EDI + 0x39c;
    FUN_00432100(0x3f800000,DAT_0062b840,700,500,0);
    if (*(int *)(unaff_EDI + 0x440) < 5) {
      *(undefined4 *)(unaff_EDI + 0x444 + *(int *)(unaff_EDI + 0x440) * 4) = DAT_0062b844;
      *(int *)(unaff_EDI + 0x440) = *(int *)(unaff_EDI + 0x440) + 1;
    }
    if (*(int *)(unaff_EDI + 0x440) < 5) {
      *(undefined4 *)(unaff_EDI + 0x444 + *(int *)(unaff_EDI + 0x440) * 4) = DAT_0062b848;
      *(int *)(unaff_EDI + 0x440) = *(int *)(unaff_EDI + 0x440) + 1;
    }
    if (*(int *)(unaff_EDI + 0x440) < 5) {
      *(undefined4 *)(unaff_EDI + 0x444 + *(int *)(unaff_EDI + 0x440) * 4) = DAT_0062b84c;
      *(int *)(unaff_EDI + 0x440) = *(int *)(unaff_EDI + 0x440) + 1;
    }
    if (*(int *)(unaff_EDI + 0x440) < 5) {
      *(undefined4 *)(unaff_EDI + 0x444 + *(int *)(unaff_EDI + 0x440) * 4) = DAT_0062b850;
      *(int *)(unaff_EDI + 0x440) = *(int *)(unaff_EDI + 0x440) + 1;
    }
    FUN_00432100(0x3f800000,DAT_0062b858,0xfa,500,0);
    FUN_00432100(0x3f800000,DAT_0062b854,0xfa,500,0);
    iVar1 = 3;
    do {
      *(undefined4 *)(iVar5 + 0xc0) = *(undefined4 *)(*(int *)(unaff_EDI + 0x70) + 0x174);
      FUN_00432280();
      iVar5 = iVar5 + 0x108;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    FUN_00432100(0x3f800000,DAT_0062b85c,0xfa,0xfa,0);
    *(undefined4 *)(unaff_EDI + 0x33c) = *(undefined4 *)(unaff_EDI + 0x278);
    FUN_00432280();
  }
  return;
}


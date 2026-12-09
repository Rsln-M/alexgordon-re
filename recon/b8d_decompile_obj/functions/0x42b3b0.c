// rea decompile_all
// name: FUN_0042b3b0
// address: 0x42b3b0
// body: available
// range: 0x42b3b0-0x42b537 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x42b524 to 0x42b2d0 FUN_0042b2d0 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0042b3b0(void)

{
  uint *puVar1;
  float fVar2;
  undefined2 extraout_var;
  int iVar3;
  uint uVar4;
  uint *unaff_EDI;
  ushort uVar5;
  
  uVar4 = 0;
  if (*unaff_EDI != 0) {
    do {
      FUN_0042b670();
      uVar4 = uVar4 + 1;
    } while (uVar4 < *unaff_EDI);
  }
  if (0 < (int)unaff_EDI[10]) {
    puVar1 = unaff_EDI + 9;
    *puVar1 = *puVar1 - 1;
    if ((int)*puVar1 < 0) {
      unaff_EDI[4] = (uint)(unaff_EDI + 5);
      unaff_EDI[10] = 0;
      DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
      iVar3 = ((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 5000) >> 0xf) + 5000;
      unaff_EDI[9] = (uint)(iVar3 * 100) / 1000;
      return iVar3 * 0x6666666c;
    }
    uVar4 = *(uint *)(*(int *)(unaff_EDI[0xb] + 4) + 0x10 + unaff_EDI[10] * 0x3c);
    unaff_EDI[4] = uVar4;
    return uVar4;
  }
  puVar1 = unaff_EDI + 9;
  *puVar1 = *puVar1 - 1;
  if (((int)*puVar1 < 0) && (0 < (int)unaff_EDI[8])) {
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    unaff_EDI[9] = (uint)((((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 5000) >> 0xf) + 5000) * 100) /
                   1000;
    unaff_EDI[10] = unaff_EDI[8] - 1;
  }
  FUN_0042b1d0();
  if ((int)unaff_EDI[7] < 1) {
LAB_0042b51c:
    uVar4 = FUN_0042b2d0();
    return uVar4;
  }
  fVar2 = (float)unaff_EDI[0xe];
  uVar5 = (ushort)(6400.0 < fVar2) << 8 | (ushort)NAN(fVar2) << 10 |
          (ushort)(fVar2 == 6400.0) << 0xe;
  if (6400.0 >= fVar2 && (fVar2 == 6400.0) == 0) {
    fVar2 = ((float)unaff_EDI[0xc] - (float)unaff_EDI[5]) *
            ((float)unaff_EDI[0xc] - (float)unaff_EDI[5]) +
            ((float)unaff_EDI[0xd] - (float)unaff_EDI[6]) *
            ((float)unaff_EDI[0xd] - (float)unaff_EDI[6]);
    uVar5 = (ushort)(fVar2 < 6400.0) << 8 | (ushort)NAN(fVar2) << 10 |
            (ushort)(fVar2 == 6400.0) << 0xe;
    if (fVar2 < 6400.0) goto LAB_0042b51c;
  }
  unaff_EDI[7] = unaff_EDI[7] - 1;
  return CONCAT22(extraout_var,uVar5);
}


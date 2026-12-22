// rea decompile_all
// name: FUN_004141c0
// address: 0x4141c0
// body: available
// range: 0x4141c0-0x414410 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004141c0(void)

{
  float fVar1;
  char cVar2;
  int iVar3;
  int unaff_EDI;
  undefined4 uVar4;
  
  FUN_00414420();
  *(undefined4 *)(unaff_EDI + 0x1d0) = 0;
  *(undefined4 *)(unaff_EDI + 0xec8) = 0;
  *(float *)(unaff_EDI + 0x1d0) = *(float *)(unaff_EDI + 0x1d0) * 0.9;
  *(float *)(unaff_EDI + 0x1d4) = *(float *)(unaff_EDI + 0x1d4) * 0.9;
  if (*(char *)(unaff_EDI + 0x28e) == '\0') {
    if (*(char *)(unaff_EDI + 0x228) < '\x01') {
      if ((*(char *)(unaff_EDI + 0x28e) != '\0') || (-1 < *(char *)(unaff_EDI + 0x228)))
      goto LAB_00414246;
      if (*(int *)(unaff_EDI + 0x534) == 1) goto LAB_00414278;
      *(undefined4 *)(unaff_EDI + 0x534) = 1;
      uVar4 = 1;
    }
    else {
LAB_0041420f:
      if (*(int *)(unaff_EDI + 0x534) == 0) goto LAB_00414278;
      *(undefined4 *)(unaff_EDI + 0x534) = 0;
      uVar4 = 0;
    }
LAB_00414271:
    FUN_004100c0(uVar4);
  }
  else {
LAB_00414246:
    if (*(char *)(unaff_EDI + 0x28a) == '\0') {
      if (0 < *(short *)(unaff_EDI + 0x27c)) goto LAB_0041420f;
      if ((*(short *)(unaff_EDI + 0x27c) < 0) && (*(int *)(unaff_EDI + 0x534) != 1)) {
        *(undefined4 *)(unaff_EDI + 0x534) = 1;
        uVar4 = 1;
        goto LAB_00414271;
      }
    }
  }
LAB_00414278:
  cVar2 = FUN_0041ced0();
  if ((cVar2 == '\0') && (*(undefined1 *)(unaff_EDI + 0x556) = 0, *(int *)(unaff_EDI + 0x55c) == -1)
     ) {
    FUN_0041bf70();
  }
  if (((*(char *)(unaff_EDI + 0x28e) == '\0') && ('\0' < *(char *)(unaff_EDI + 0x22a))) ||
     ((*(short *)(unaff_EDI + 0x288) != 0 &&
      ('\0' < (char)((0 < *(short *)(unaff_EDI + 0x288)) * '\x02' + -1))))) {
LAB_00414368:
    if ((*(int *)(unaff_EDI + 0x558) == 0) || (*(int *)(unaff_EDI + 0x55c) == -1)) {
      FUN_0040e840(unaff_EDI,0,1);
      *(undefined4 *)(unaff_EDI + 0x558) = 0x32;
      *(undefined4 *)(unaff_EDI + 0x55c) = 1;
      FUN_00496f90();
    }
    *(undefined4 *)(unaff_EDI + 0x1094) = 1;
  }
  else {
    if (*(char *)(unaff_EDI + 0x28e) == '\0') {
      if (*(char *)(unaff_EDI + 0x22e) != '\0') goto LAB_00414368;
      if ((*(char *)(unaff_EDI + 0x28e) != '\0') || (-1 < *(char *)(unaff_EDI + 0x22a)))
      goto LAB_004142f3;
    }
    else {
LAB_004142f3:
      if (((*(short *)(unaff_EDI + 0x288) == 0) ||
          (-1 < (char)((0 < *(short *)(unaff_EDI + 0x288)) * '\x02' + -1))) &&
         ((*(char *)(unaff_EDI + 0x28e) != '\0' || (*(char *)(unaff_EDI + 0x22c) == '\0'))))
      goto LAB_004143ae;
    }
    if ((*(int *)(unaff_EDI + 0x558) == 0) || (*(int *)(unaff_EDI + 0x55c) == 1)) {
      FUN_0040e840(unaff_EDI,0,1);
      *(undefined4 *)(unaff_EDI + 0x558) = 0x32;
      *(undefined4 *)(unaff_EDI + 0x55c) = 0xffffffff;
      FUN_00496f90();
    }
    *(undefined4 *)(unaff_EDI + 0x1094) = 0xffffffff;
  }
LAB_004143ae:
  if (*(int *)(unaff_EDI + 0x558) != 0) {
    iVar3 = *(int *)(unaff_EDI + 0x558) + -1;
    *(int *)(unaff_EDI + 0x558) = iVar3;
    fVar1 = (float)iVar3;
    if (iVar3 < 0) {
      fVar1 = fVar1 + 4.2949673e+09;
    }
    FUN_0041fa00((fVar1 * (float)*(int *)(unaff_EDI + 0x55c) * 0.2) / 50.0,0x40400000);
  }
  return;
}


// rea decompile_all
// name: FUN_0041c160
// address: 0x41c160
// body: available
// range: 0x41c160-0x41c58a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041c160(void)

{
  float fVar1;
  float fVar2;
  short sVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  short sVar8;
  int in_EAX;
  uint uVar9;
  uint uVar10;
  short sVar11;
  int unaff_ESI;
  short *unaff_EDI;
  float10 fVar12;
  short sStack_30;
  short sStack_2c;
  short sStack_28;
  short sStack_24;
  
  if (*(char *)(unaff_ESI + 0x28e) != '\0') {
    *(undefined1 *)(unaff_ESI + 0x28a) = 1;
    *(short *)(unaff_ESI + 0x280) = *unaff_EDI;
    *(short *)(unaff_ESI + 0x282) = unaff_EDI[1];
    *(undefined2 *)(unaff_ESI + 0x286) = 0;
    *(undefined2 *)(unaff_ESI + 0x288) = 0;
    *(undefined2 *)(unaff_ESI + 0x27c) = 0;
    *(undefined2 *)(unaff_ESI + 0x27e) = 0;
    *(undefined2 *)(unaff_ESI + 0x10a0) = 0;
    *(undefined2 *)(unaff_ESI + 0x10a2) = 0;
  }
  fVar5 = *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
  fVar6 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10);
  fVar1 = *(float *)(unaff_ESI + 0x1c8);
  fVar2 = *(float *)(unaff_ESI + 0x1cc);
  if (in_EAX < 1) {
    if ((in_EAX < 0) &&
       ((*(char *)(unaff_ESI + 0x28a) != '\0' || (*(char *)(unaff_ESI + 0x28d) != '\0')))) {
      *(undefined1 *)(unaff_ESI + 0x28a) = 0;
      FUN_00518a40();
      *(undefined1 *)(unaff_ESI + 0x28d) = 0;
      *(short *)(unaff_ESI + 0x280) = *unaff_EDI;
      *(short *)(unaff_ESI + 0x282) = unaff_EDI[1];
    }
  }
  else if ((*(char *)(unaff_ESI + 0x28a) == '\0') || (*(char *)(unaff_ESI + 0x28d) != '\0')) {
    *(undefined1 *)(unaff_ESI + 0x28a) = 1;
    FUN_00518a40();
    *(undefined1 *)(unaff_ESI + 0x28d) = 0;
    *(short *)(unaff_ESI + 0x280) = *unaff_EDI;
    *(short *)(unaff_ESI + 0x282) = unaff_EDI[1];
  }
  if (*(char *)(unaff_ESI + 0x28a) != '\0') {
    uVar9 = (int)*(short *)(unaff_ESI + 0x280) - (int)*unaff_EDI;
    uVar10 = (int)uVar9 >> 0x1f;
    if ((0x19 < (int)((uVar9 ^ uVar10) - uVar10)) ||
       (uVar9 = (int)*(short *)(unaff_ESI + 0x282) - (int)unaff_EDI[1], uVar10 = (int)uVar9 >> 0x1f,
       0x19 < (int)((uVar9 ^ uVar10) - uVar10))) {
      *(undefined1 *)(unaff_ESI + 0x28a) = 0;
      FUN_00518a40();
      *(short *)(unaff_ESI + 0x280) = *unaff_EDI;
      *(short *)(unaff_ESI + 0x282) = unaff_EDI[1];
    }
    if (*(char *)(unaff_ESI + 0x28a) != '\0') {
      *(undefined2 *)(unaff_ESI + 0x286) = 0;
      *(undefined2 *)(unaff_ESI + 0x288) = 0;
      *(undefined2 *)(unaff_ESI + 0x27c) = 0;
      *(undefined2 *)(unaff_ESI + 0x27e) = 0;
      *(undefined2 *)(unaff_ESI + 0x10a0) = 0;
      *(undefined2 *)(unaff_ESI + 0x10a2) = 0;
      return;
    }
  }
  if ((*(char *)(unaff_ESI + 0x284) != '\0') &&
     (uVar9 = (int)*unaff_EDI - (int)*(short *)(unaff_ESI + 0x280), uVar10 = (int)uVar9 >> 0x1f,
     0x3c < (int)((uVar9 ^ uVar10) - uVar10))) {
    *(undefined1 *)(unaff_ESI + 0x284) = 0;
  }
  if ((*(char *)(unaff_ESI + 0x285) != '\0') &&
     (uVar9 = (int)unaff_EDI[1] - (int)*(short *)(unaff_ESI + 0x282), uVar10 = (int)uVar9 >> 0x1f,
     0x19 < (int)((uVar9 ^ uVar10) - uVar10))) {
    *(undefined1 *)(unaff_ESI + 0x285) = 0;
  }
  iVar4 = *(int *)(unaff_ESI + 0x28);
  fVar7 = _DAT_0062f554 + _DAT_00628ab0 + (fVar6 - _DAT_0062f54c * *(float *)(iVar4 + 0x1c4));
  sStack_2c = (short)(int)ROUND(((fVar1 + fVar5) - *(float *)(iVar4 + 0x1c0) * _DAT_0062f548) +
                                _DAT_00628aac + _DAT_0062f550);
  sStack_30 = (short)(int)ROUND(_DAT_0062f550 +
                                _DAT_00628aac + (fVar5 - _DAT_0062f548 * *(float *)(iVar4 + 0x1c0)))
  ;
  sStack_24 = (short)(int)ROUND(_DAT_0062f554 +
                                ((fVar6 + fVar2) - *(float *)(iVar4 + 0x1c4) * _DAT_0062f54c) +
                                _DAT_00628ab0);
  sStack_28 = (short)(int)ROUND(fVar7);
  sVar8 = (short)(((int)sStack_28 + (int)sStack_24) / 2);
  sVar11 = (short)(((int)sStack_30 + (int)sStack_2c) / 2);
  fVar12 = (float10)FUN_005deb8a();
  *(float *)(unaff_ESI + 0xf28) = -(float)fVar12;
  sVar3 = *unaff_EDI;
  if ((sVar3 < sStack_30) || (sStack_2c < sVar3)) {
    if (*(char *)(unaff_ESI + 0x284) == '\0') {
      *(short *)(unaff_ESI + 0x286) = sVar3 - sVar11;
    }
    else {
      *(undefined2 *)(unaff_ESI + 0x286) = 0;
    }
    *(short *)(unaff_ESI + 0x27c) = *unaff_EDI - sVar11;
  }
  else {
    *(undefined2 *)(unaff_ESI + 0x286) = 0;
    *(undefined2 *)(unaff_ESI + 0x27c) = 0;
    *(undefined1 *)(unaff_ESI + 0x284) = 1;
    *(short *)(unaff_ESI + 0x280) = *unaff_EDI;
  }
  sVar3 = unaff_EDI[1];
  if ((sVar3 < sStack_28) || (sStack_24 < sVar3)) {
    if (*(char *)(unaff_ESI + 0x285) == '\0') {
      *(short *)(unaff_ESI + 0x288) = sVar3 - sVar8;
    }
    else {
      *(undefined2 *)(unaff_ESI + 0x288) = 0;
    }
    *(short *)(unaff_ESI + 0x27e) = unaff_EDI[1] - sVar8;
  }
  else {
    *(undefined2 *)(unaff_ESI + 0x288) = 0;
    *(undefined1 *)(unaff_ESI + 0x285) = 1;
    *(short *)(unaff_ESI + 0x282) = unaff_EDI[1];
    *(undefined2 *)(unaff_ESI + 0x27e) = 0;
  }
  *(short *)(unaff_ESI + 0x10a0) = *unaff_EDI - sVar11;
  sStack_24 = (short)(int)ROUND(fVar7);
  *(short *)(unaff_ESI + 0x10a2) = unaff_EDI[1] - sStack_24;
  return;
}


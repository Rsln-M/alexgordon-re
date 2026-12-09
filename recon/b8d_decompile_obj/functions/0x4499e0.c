// rea decompile_all
// name: FUN_004499e0
// address: 0x4499e0
// body: available
// range: 0x4499e0-0x449f1e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004499e0(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  ushort uVar5;
  ushort uVar4;
  int iVar6;
  int unaff_EDI;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  float local_114;
  float local_110;
  
  *(undefined4 *)(unaff_EDI + 0x288) = 5;
  if (*(int *)(unaff_EDI + 0x2cc) != 0) {
    if (*(char *)(unaff_EDI + 0x298) != '\0') {
      iVar6 = *(int *)(*(int *)(unaff_EDI + 0x70) + 0x170);
      iVar2 = *(int *)(iVar6 + 0x58) * 0x343fd + 0x269ec3;
      *(int *)(iVar6 + 0x58) = iVar2;
      iVar6 = *(int *)(unaff_EDI + 0x2cc);
      *(float *)(iVar6 + 0x248) = (float)(iVar2 >> 0x10 & 0x7fff) * 90.0 * 3.0517578e-05 + 90.0;
      *(undefined4 *)(iVar6 + 0x244) = 0x41a00000;
    }
    iVar6 = DAT_00628aec * 0x343fd + 0x269ec3;
    iVar2 = (iVar6 >> 0x10) * (int)*(short *)(unaff_EDI + 0x2b2);
    DAT_00628aec = iVar6 * 0x343fd + 0x269ec3;
    iVar3 = (DAT_00628aec >> 0x10) * (int)*(short *)(unaff_EDI + 0x2b0);
    sVar1 = *(short *)(unaff_EDI + 0x2ae);
    iVar6 = *(int *)(unaff_EDI + 0x2cc);
    *(float *)(iVar6 + 0x1d0) =
         (float)(((int)(iVar3 + (iVar3 >> 0x1f & 0x7fffU)) >> 0xf) +
                (int)*(short *)(unaff_EDI + 0x2ac)) / 100.0;
    *(float *)(iVar6 + 0x1d4) =
         (float)((int)sVar1 + ((int)(iVar2 + (iVar2 >> 0x1f & 0x7fffU)) >> 0xf)) / 100.0;
    local_114 = *(float *)(unaff_EDI + 0x1c0) + *(float *)(unaff_EDI + 0xc) +
                *(float *)(unaff_EDI + 0x1c8) * 0.5;
    local_110 = *(float *)(unaff_EDI + 0x1c4) + *(float *)(unaff_EDI + 0x10) +
                *(float *)(unaff_EDI + 0x1cc) * 0.5;
    (**(code **)(**(int **)(unaff_EDI + 0x2cc) + 0x78))(&local_114);
    iVar6 = *(int *)(unaff_EDI + 0x2cc);
    local_114 = (float)(int)*(short *)(unaff_EDI + 0x2b6) / 100.0;
    *(float *)(iVar6 + 0x22c) = (float)(int)*(short *)(unaff_EDI + 0x2b4) / 100.0;
    *(float *)(iVar6 + 0x230) = local_114;
    *(undefined4 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2a8) = *(undefined4 *)(unaff_EDI + 700);
    *(undefined2 *)(*(int *)(unaff_EDI + 0x2cc) + 0x1e2) = 300;
    iVar6 = *(int *)(unaff_EDI + 0x2cc);
    uVar4 = *(ushort *)(iVar6 + 0x274);
    if ((0 < *(int *)(unaff_EDI + 0x29c)) || (*(char *)(unaff_EDI + 0x29a) == '\0')) {
      uVar4 = uVar4 & 0xff7f;
    }
    uVar5 = uVar4 | 0x40;
    if (*(char *)(unaff_EDI + 0x29a) == '\0') {
      uVar5 = uVar4 | 0x140;
    }
    *(ushort *)(iVar6 + 0x274) = uVar5;
    if ((uVar5 & 0x30) == 0) {
      *(undefined2 *)(iVar6 + 0x218) = 0x66;
      *(undefined2 *)(iVar6 + 0x21a) = 0x62;
    }
    else {
      *(undefined2 *)(iVar6 + 0x218) = 4;
      *(undefined2 *)(iVar6 + 0x21a) = 0;
    }
    FUN_0043e130();
    _strncpy((char *)(*(int *)(unaff_EDI + 0x2cc) + 0x24c),(char *)(unaff_EDI + 0x244),0x20);
    switch(*(undefined1 *)(unaff_EDI + 0x284)) {
    case 0:
      iVar2 = FUN_0044a380();
      iVar6 = *(int *)(unaff_EDI + 0x2cc);
      uVar9 = 200;
      uVar8 = 100;
      uVar7 = 300;
      FUN_0041fb10(0,0,0,0x3f800000,0x3f800000,0x3f800000);
      FUN_0041fb10(*(undefined4 *)(iVar6 + 0xc),*(undefined4 *)(iVar6 + 0x10),0,0x41000000,
                   0x3f800000,0x3f800000);
      FUN_00432100(0x41f00000,DAT_0062b968,uVar7,uVar8,uVar9);
      *(undefined4 *)(iVar2 + 0xc0) = *(undefined4 *)(*(int *)(unaff_EDI + 0x70) + 0x174);
      *(undefined1 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2b1) = 9;
      break;
    case 1:
      *(undefined1 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2b0) = 8;
      break;
    case 2:
      *(undefined1 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2b1) = 7;
      break;
    case 3:
      iVar2 = FUN_0044a380();
      iVar6 = *(int *)(unaff_EDI + 0x2cc);
      uVar9 = 200;
      uVar8 = 100;
      uVar7 = 300;
      FUN_0041fb10(0,0,0,0x3f800000,0x3f800000,0x3f800000);
      FUN_0041fb10(*(undefined4 *)(iVar6 + 0xc),*(undefined4 *)(iVar6 + 0x10),0,0x41000000,
                   0x3f800000,0x3f800000);
      FUN_00432100(0x41f00000,DAT_0062b93c,uVar7,uVar8,uVar9);
      *(undefined4 *)(iVar2 + 0xc0) = *(undefined4 *)(*(int *)(unaff_EDI + 0x70) + 0x174);
      *(undefined1 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2b1) = 5;
      break;
    case 4:
      *(undefined1 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2b1) = 6;
      break;
    case 7:
      iVar2 = FUN_0044a380();
      iVar6 = *(int *)(unaff_EDI + 0x2cc);
      uVar9 = 200;
      uVar8 = 200;
      uVar7 = 200;
      FUN_0041fb10(0,0,0,0x3f800000,0x3f800000,0x3f800000);
      FUN_0041fb10(*(undefined4 *)(iVar6 + 0xc),*(undefined4 *)(iVar6 + 0x10),0,0x41000000,
                   0x3f800000,0x3f800000);
      FUN_00432100(0x428c0000,DAT_0062b96c,uVar7,uVar8,uVar9);
      *(undefined4 *)(iVar2 + 0xc0) = *(undefined4 *)(*(int *)(unaff_EDI + 0x70) + 0x174);
      *(undefined1 *)(*(int *)(unaff_EDI + 0x2cc) + 0x2b1) = 10;
    }
    if (*(char *)(unaff_EDI + 0x29a) == '\0') {
      *(undefined4 *)(unaff_EDI + 0x2cc) = 0;
      FUN_004498a0();
    }
    FUN_004086f0(unaff_EDI + 0x264,0x3f800000);
  }
  return;
}


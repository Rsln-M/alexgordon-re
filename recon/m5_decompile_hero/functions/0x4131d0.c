// rea decompile_all
// name: FUN_004131d0
// address: 0x4131d0
// body: available
// range: 0x4131d0-0x4138d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004131d0(void)

{
  float fVar1;
  float fVar2;
  char cVar3;
  float *pfVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  float *pfVar8;
  int unaff_EDI;
  undefined4 uVar9;
  
  iVar7 = *(int *)(unaff_EDI + 0xec8);
  *(undefined4 *)(unaff_EDI + 0xec8) = 0;
  FUN_00414420();
  if ((*(char *)(unaff_EDI + 0x555) == '\0') ||
     (cVar3 = (**(code **)(**(int **)(*(int *)(unaff_EDI + 0x70) + 0x170) + 0x14))(), cVar3 != '\0')
     ) {
    fVar1 = *(float *)(unaff_EDI + 0x1d0);
    fVar2 = 0.9;
  }
  else {
    fVar1 = *(float *)(unaff_EDI + 0x1d0);
    fVar2 = 0.99;
  }
  pfVar8 = (float *)(unaff_EDI + 0x1d0);
  *pfVar8 = fVar1 * fVar2;
  *(float *)(unaff_EDI + 0x1d4) = fVar2 * *(float *)(unaff_EDI + 0x1d4);
  if (*(char *)(unaff_EDI + 0x28e) == '\0') {
    if (*(char *)(unaff_EDI + 0x228) < '\x01') {
      if ((*(char *)(unaff_EDI + 0x28e) != '\0') || (-1 < *(char *)(unaff_EDI + 0x228)))
      goto LAB_00413289;
      if (*(int *)(unaff_EDI + 0x534) == 1) goto LAB_004132bc;
      *(undefined4 *)(unaff_EDI + 0x534) = 1;
      uVar9 = 1;
    }
    else {
LAB_00413250:
      if (*(int *)(unaff_EDI + 0x534) == 0) goto LAB_004132bc;
      *(undefined4 *)(unaff_EDI + 0x534) = 0;
      uVar9 = 0;
    }
LAB_004132b5:
    FUN_004100c0(uVar9);
  }
  else {
LAB_00413289:
    if (*(char *)(unaff_EDI + 0x28a) == '\0') {
      if (0 < *(short *)(unaff_EDI + 0x27c)) goto LAB_00413250;
      if ((*(short *)(unaff_EDI + 0x27c) < 0) && (*(int *)(unaff_EDI + 0x534) != 1)) {
        *(undefined4 *)(unaff_EDI + 0x534) = 1;
        uVar9 = 1;
        goto LAB_004132b5;
      }
    }
  }
LAB_004132bc:
  if ((*(char *)(unaff_EDI + 0x555) == '\0') ||
     (cVar3 = (**(code **)(**(int **)(*(int *)(unaff_EDI + 0x70) + 0x170) + 0x14))(), cVar3 != '\0')
     ) {
    if (*(char *)(unaff_EDI + 0x28e) == '\0') {
      cVar3 = *(char *)(unaff_EDI + 0x228);
    }
    else {
      cVar3 = '\0';
    }
    if (cVar3 != *(char *)(unaff_EDI + 0x538)) {
      *pfVar8 = 0.0;
    }
  }
  if (*(char *)(unaff_EDI + 0x549) == '\0') {
    if ((*(char *)(unaff_EDI + 0x555) == '\0') ||
       (cVar3 = (**(code **)(**(int **)(*(int *)(unaff_EDI + 0x70) + 0x170) + 0x14))(),
       cVar3 != '\0')) {
      fVar1 = 1.0;
    }
    else {
      fVar1 = 0.04;
    }
    if ((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x22e) != '\0')) {
      *(undefined1 *)(unaff_EDI + 0x560) = 1;
      if (*(char *)(unaff_EDI + 0x28e) == '\0') {
        cVar3 = *(char *)(unaff_EDI + 0x228);
      }
      else {
        cVar3 = '\0';
      }
      uVar9 = 0x3f400000;
      fVar1 = (float)(int)cVar3 * 0.1 * fVar1;
    }
    else if (*(char *)(unaff_EDI + 0x553) == '\0') {
      if (*(char *)(unaff_EDI + 0x28e) == '\0') {
        cVar3 = *(char *)(unaff_EDI + 0x228);
      }
      else {
        cVar3 = '\0';
      }
      uVar9 = 0x3fc00000;
      fVar1 = (float)(int)cVar3 * 0.1 * fVar1;
    }
    else {
      if (*(char *)(unaff_EDI + 0x28e) == '\0') {
        cVar3 = *(char *)(unaff_EDI + 0x228);
      }
      else {
        cVar3 = '\0';
      }
      uVar9 = 0x40400000;
      fVar1 = (float)(int)cVar3 * fVar1;
    }
  }
  else {
    if (*(char *)(unaff_EDI + 0x28e) == '\0') {
      cVar3 = *(char *)(unaff_EDI + 0x228);
    }
    else {
      cVar3 = '\0';
    }
    uVar9 = 0x40400000;
    fVar1 = (float)(int)cVar3;
  }
  FUN_0041fa00(fVar1,uVar9);
  fVar1 = *(float *)(unaff_EDI + 0x1d4) + 0.6;
  *(float *)(unaff_EDI + 0x1d4) = fVar1;
  *(uint *)(unaff_EDI + 0x1090) = (uint)(*(int *)(unaff_EDI + 0x534) == 0) * 2 + -1;
  if ((((*(char *)(unaff_EDI + 0x549) == '\0') && (!NAN(fVar1) && 0.0 < fVar1 != (fVar1 == 0.0))) &&
      (*(undefined4 *)(unaff_EDI + 0x574) = 0, *(char *)(unaff_EDI + 0x54c) != '\0')) &&
     (cVar3 = FUN_0041ce50(), cVar3 == '\0')) {
    FUN_004086f0("HERO_LAND",0x3f800000);
    FUN_0041c700();
  }
  if (*(char *)(unaff_EDI + 0xed4) != '\0') {
    FUN_0040e840(unaff_EDI,0,0);
  }
  if ((*(char *)(unaff_EDI + 0x1e8) == '\x15') &&
     (*(int *)(unaff_EDI + 0x200) == *(int *)(unaff_EDI + 0x204))) {
    return;
  }
  if (*(int *)(unaff_EDI + 0x574) == 0) {
    if ((*(char *)(unaff_EDI + 0x28e) == '\0') &&
       (((*(char *)(unaff_EDI + 0x22c) != '\0' ||
         ((*(char *)(unaff_EDI + 0x28e) == '\0' && (*(char *)(unaff_EDI + 0x22a) < '\0')))) &&
        (*(char *)(unaff_EDI + 0x549) == '\0')))) {
      FUN_0041bf70();
      return;
    }
  }
  else if (*(int *)(unaff_EDI + 0x574) == 1) {
    if (*(char *)(unaff_EDI + 0x554) == '\0') {
      if (((*(char *)(unaff_EDI + 0x28e) != '\0') ||
          (*(char *)(unaff_EDI + 0x22c) == *(char *)(unaff_EDI + 0x22d))) ||
         (*(char *)(unaff_EDI + 0x22c) == '\0')) {
        if (*(char *)(unaff_EDI + 0x28e) == '\0') {
          cVar3 = *(char *)(unaff_EDI + 0x22a);
        }
        else {
          cVar3 = '\0';
        }
        if (((cVar3 == *(char *)(unaff_EDI + 0x22b)) || (*(char *)(unaff_EDI + 0x28e) != '\0')) ||
           (*(char *)(unaff_EDI + 0x22a) == '\0')) goto LAB_00413575;
      }
      if (*(uint *)(unaff_EDI + 0x564) < (uint)(*(int *)(unaff_EDI + 0x568) * 0x50) / 100) {
        FUN_0041bf70();
      }
    }
LAB_00413575:
    if (*(int *)(unaff_EDI + 0x564) == 0) {
      *(undefined4 *)(unaff_EDI + 0x574) = 0;
    }
    else {
      fVar1 = (float)*(int *)(unaff_EDI + 0x568);
      if (*(int *)(unaff_EDI + 0x568) < 0) {
        fVar1 = fVar1 + 4.2949673e+09;
      }
      pfVar4 = (float *)FUN_0041f9c0(fVar1);
      *pfVar8 = *pfVar8 + *pfVar4;
      *(float *)(unaff_EDI + 0x1d4) = pfVar4[1] + *(float *)(unaff_EDI + 0x1d4);
      *(int *)(unaff_EDI + 0x564) = *(int *)(unaff_EDI + 0x564) + -1;
    }
  }
  if ((*(char *)(unaff_EDI + 0x549) != '\0') &&
     (fVar1 = *(float *)(unaff_EDI + 0x1d4), !NAN(fVar1) && 0.0 < fVar1 != (fVar1 == 0.0))) {
    FUN_0040e840(unaff_EDI,0,0);
    return;
  }
  if (((*(char *)(unaff_EDI + 0x54e) != '\0') && (0.0 < ABS(*pfVar8))) &&
     (cVar3 = FUN_0041ce50(), cVar3 == '\0')) {
    FUN_0041c590();
  }
  if ((*(char *)(unaff_EDI + 0x1e8) == '\x14') &&
     (*(int *)(unaff_EDI + 0x200) == *(int *)(unaff_EDI + 0x204))) {
    return;
  }
  if (0 < *(int *)(unaff_EDI + 0x574)) {
    return;
  }
  if (*(char *)(unaff_EDI + 0x553) == '\0') {
    *(undefined4 *)(unaff_EDI + 0x1098) = 1;
  }
  if ((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x228) != '\0')) {
    if ((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x22e) != '\0')) {
      FUN_00496f90();
      FUN_0040e840(unaff_EDI,1,0);
      return;
    }
    if (*(char *)(unaff_EDI + 0x553) == '\0') {
      FUN_00496f90();
      FUN_0040e840(unaff_EDI,1,0);
      return;
    }
    FUN_00496f90();
    FUN_0040e840(unaff_EDI,1,0);
    return;
  }
  *(undefined4 *)(unaff_EDI + 0x1098) = 1;
  if ((*(char *)(unaff_EDI + 0x28e) == '\0') && ('\0' < *(char *)(unaff_EDI + 0x22a))) {
    *(undefined4 *)(unaff_EDI + 0x1094) = 1;
  }
  else if ((*(char *)(unaff_EDI + 0x28a) == '\0') &&
          ((uVar6 = *(int *)(DAT_0062f21c + 0x14dc) - 300,
           0x96 < (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) &&
           (*(char *)(unaff_EDI + 0x54a) == '\0')))) {
    iVar5 = 0;
    if (uVar6 != 0) {
      iVar5 = (uint)(0 < (int)uVar6) * 2 + -1;
    }
    *(int *)(unaff_EDI + 0x1094) = iVar5;
  }
  uVar6 = iVar7 + 10;
  *(uint *)(unaff_EDI + 0xec8) = uVar6;
  if (uVar6 < *(uint *)(unaff_EDI + 0xecc)) {
switchD_004137e6_caseD_2:
    FUN_0040e840(unaff_EDI,1,0);
  }
  else {
    switch(*(char *)(unaff_EDI + 0x1e8)) {
    case '\x01':
      iVar7 = FUN_004095d0(3);
      *(int *)(unaff_EDI + 0xed0) = iVar7 + 1;
      iVar7 = FUN_004095d0(100);
      if (iVar7 < 0x32) {
        FUN_0040e840(unaff_EDI,1,0);
        return;
      }
      FUN_0040e840(unaff_EDI,0,0);
      return;
    default:
      goto switchD_004137e6_caseD_2;
    case '\x05':
      if (*(uint *)(unaff_EDI + 0xed0) <= *(uint *)(unaff_EDI + 0x200)) {
LAB_0041384e:
        FUN_0040e840(unaff_EDI,1,0);
        *(undefined4 *)(unaff_EDI + 0xec8) = 0;
        iVar7 = FUN_004095d0(2000);
        *(int *)(unaff_EDI + 0xecc) = iVar7 + 2000;
        return;
      }
      break;
    case '\x06':
      if (*(uint *)(unaff_EDI + 0xed0) <= *(uint *)(unaff_EDI + 0x200)) {
        FUN_0040e840(unaff_EDI,0,0);
        return;
      }
      break;
    case '\a':
      if (*(int *)(unaff_EDI + 0x200) != *(int *)(unaff_EDI + 0x204)) {
        if ((*(byte *)(unaff_EDI + 0x1fc) & 2) == 0) {
          FUN_0040e840(unaff_EDI,1,0);
          return;
        }
        goto LAB_0041384e;
      }
    }
  }
  return;
}


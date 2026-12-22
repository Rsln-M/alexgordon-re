// rea decompile_all
// name: FUN_0041d3c0
// address: 0x41d3c0
// body: available
// range: 0x41d3c0-0x41d8a5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041d3c0(int *param_1)

{
  short sVar1;
  int *piVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  int in_ECX;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float local_18;
  undefined1 auStack_14 [16];
  
  sVar1 = *(short *)(param_1[0xb] + 4);
  if ((sVar1 == 0x451) && (*(int *)(in_ECX + 0xeec) == 0)) {
    (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x20))(param_1);
    *(undefined4 *)(in_ECX + 0xeec) = 1;
    FUN_00410000(0x3f800000);
    FUN_00410140(0x3f800000);
    return;
  }
  if (sVar1 == 0x466) {
    if (*(int *)(in_ECX + 0xee8) != 0) {
      return;
    }
    *(undefined4 *)(in_ECX + 0xee8) = 4;
    piVar2 = *(int **)(*(int *)(in_ECX + 0x70) + 0x170);
    if (*(char *)((int)piVar2 + 0x1419) == '\0') {
      (**(code **)(*piVar2 + 8))(piVar2[0x1a] + -1,0);
    }
    else {
      (**(code **)(*piVar2 + 0x24))();
    }
    *(undefined1 *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x1418) = 1;
    return;
  }
  if (sVar1 == 0x460) {
    *(undefined1 *)(in_ECX + 0x1070) = 1;
    piVar2 = *(int **)(*(int *)(in_ECX + 0x70) + 0x170);
    (**(code **)(*piVar2 + 0x10))((float)piVar2[0x1d] + 100.0,0);
    return;
  }
  if (((((*(char *)(in_ECX + 0xef0) != '\0') || (sVar1 != 0x455)) ||
       ((int *)param_1[1] == (int *)0x0)) ||
      (iVar5 = (**(code **)(*(int *)param_1[1] + 0x3c))(), *(uint *)(iVar5 + 0x1d0) < 2)) &&
     (((sVar1 = *(short *)(param_1[0xb] + 4), sVar1 != 0x44e || ((short)param_1[0x89] == 0)) &&
      (sVar1 != 0x45b)))) {
    if (((sVar1 == 0x458) && ((char)param_1[0x8c] == '\0')) &&
       (FUN_00475f10(), *(int *)(in_ECX + 0x574) < 1)) {
      FUN_0040e840(in_ECX,0,0);
      FUN_004086f0("HERO_KICK",0x3f800000);
    }
    if (*(short *)(param_1[0xb] + 4) != 0x45a) {
      return;
    }
    if (in_ECX == param_1[0x9e]) {
      return;
    }
    if (in_ECX == param_1[0x9f]) {
      return;
    }
    if ((*(ushort *)(param_1 + 0x9d) & 0x200) == 0) {
      return;
    }
    if ((float)param_1[0x8c] <= 0.0) {
      return;
    }
    if (0 < *(int *)(in_ECX + 0x1084)) {
      return;
    }
    (**(code **)(*param_1 + 0x60))(&local_18);
    (**(code **)(*param_1 + 0x68))(auStack_14,&fStack_24);
    fVar3 = (fStack_1c + fStack_24 + fStack_2c * 0.5) -
            (*(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc) +
            *(float *)(in_ECX + 0x1c8) * 0.5);
    FUN_0043e510();
    if (fVar3 == 0.0) {
      iVar5 = 0;
    }
    else if (fVar3 <= 0.0) {
      iVar5 = -1;
    }
    else {
      iVar5 = 1;
    }
    param_1[0x74] =
         (int)((float)param_1[0x74] + (float)iVar5 * (ABS(*(float *)(in_ECX + 0x1d0)) + 5.0));
    param_1[0x75] = (int)((float)param_1[0x75] - 5.0);
    param_1[0x88] = 0x3f800000;
    param_1[0x8a] = 0x3f333333;
    *(undefined4 *)(in_ECX + 0x1084) = 0xf;
    if (*(int *)(in_ECX + 0x574) < 1) {
      FUN_0040e840(in_ECX,0,0);
      FUN_004086f0("HERO_KICK",0x3f800000);
      return;
    }
    return;
  }
  (**(code **)(*param_1 + 0x60))(&local_18);
  (**(code **)(*param_1 + 0x68))(&fStack_24,auStack_14);
  fStack_24 = fStack_2c + fStack_24;
  fStack_20 = fStack_28 + fStack_20;
  fVar3 = (local_18 + fStack_20) -
          (*(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x1cc));
  fVar4 = (fStack_1c + fStack_24) -
          (*(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x1c8));
  fVar3 = fVar4 * fVar4 + fVar3 * fVar3;
  if ((*(int *)(in_ECX + 0xef4) == 0) || (fVar3 < *(float *)(in_ECX + 0xef8))) {
    FUN_0041f900(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x1d0),
                 *(float *)(in_ECX + 0x1c0) * 0.25,*(float *)(in_ECX + 0x1c8) * 0.25);
    FUN_0041f900(*(undefined4 *)(in_ECX + 0x10),*(undefined4 *)(in_ECX + 0x1d4),
                 *(undefined4 *)(in_ECX + 0x1c4),*(float *)(in_ECX + 0x1cc) / 6.0);
    if ((NAN(fStack_24) || NAN(fStack_3c)) || fStack_24 < fStack_3c == (fStack_24 == fStack_3c)) {
      if (fStack_34 <= fStack_24) goto LAB_0041d6b7;
    }
    else if (fStack_1c + fStack_24 <= fStack_3c) goto LAB_0041d6b7;
    if ((NAN(fStack_20) || NAN(fStack_38)) || fStack_20 < fStack_38 == (fStack_20 == fStack_38)) {
      if (fStack_30 <= fStack_20) goto LAB_0041d6b7;
    }
    else if (local_18 + fStack_20 <= fStack_38) goto LAB_0041d6b7;
    *(int **)(in_ECX + 0xef4) = param_1;
    *(float *)(in_ECX + 0xef8) = fVar3;
  }
LAB_0041d6b7:
  iVar5 = *(int *)(in_ECX + 0xefc);
  if ((iVar5 == 0) || (param_1[1] != *(int *)(iVar5 + 4))) {
    return;
  }
  *(int *)(in_ECX + 0xf00) = iVar5;
  return;
}


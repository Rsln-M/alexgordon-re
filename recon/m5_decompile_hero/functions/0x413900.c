// rea decompile_all
// name: FUN_00413900
// address: 0x413900
// body: available
// range: 0x413900-0x4140f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00413900(int param_1)

{
  float *pfVar1;
  float fVar2;
  byte bVar3;
  int *piVar4;
  float fVar5;
  undefined1 uVar6;
  char cVar7;
  int iVar8;
  float *pfVar9;
  float10 fVar10;
  undefined4 uVar11;
  int local_2c;
  int local_24;
  
  if ((*(byte *)(*(int *)(param_1 + 0x70) + 0x178) & 1) != 0) {
    *(undefined1 *)(param_1 + 0x550) = *(undefined1 *)(param_1 + 0x54f);
    bVar3 = *(byte *)(*(int *)(param_1 + 0x70) + 0x178);
    if (((bVar3 & 2) == 0) ||
       (((bVar3 & 1) != 0 &&
        (*(float *)(param_1 + 0x1c4) + *(float *)(param_1 + 0x10) + *(float *)(param_1 + 0x1cc) <=
         0.0)))) {
      uVar6 = 0;
    }
    else {
      uVar6 = 1;
    }
    *(undefined1 *)(param_1 + 0x54f) = uVar6;
  }
  if (*(char *)(param_1 + 0x1070) == '\0') {
    if (((*(int *)(param_1 + 0x1078) != 0) && (*(int *)(DAT_0062f224 + 0x4b4) != 0)) &&
       (*(int **)(param_1 + 0x1078) != (int *)0x0)) {
      (**(code **)(**(int **)(param_1 + 0x1078) + 4))();
      *(undefined4 *)(param_1 + 0x1078) = 0;
    }
  }
  else if (*(int *)(param_1 + 0x1078) == 0) {
    FUN_00496c80();
  }
  *(undefined1 *)(param_1 + 0x1070) = 0;
  if (*(char *)(param_1 + 0x28e) == '\0') {
    if (*(char *)(param_1 + 0x228) < '\x01') {
      if ((*(char *)(param_1 + 0x28e) != '\0') || (-1 < *(char *)(param_1 + 0x228)))
      goto LAB_004139f5;
LAB_00413a0c:
      if (*(int *)(param_1 + 0x534) != 1) {
        uVar11 = 1;
        *(undefined4 *)(param_1 + 0x534) = 1;
        goto LAB_00413a1b;
      }
    }
    else {
LAB_004139cc:
      if (*(int *)(param_1 + 0x534) != 0) {
        *(undefined4 *)(param_1 + 0x534) = 0;
        uVar11 = 0;
LAB_00413a1b:
        FUN_004100c0(uVar11);
      }
    }
  }
  else {
LAB_004139f5:
    if (*(char *)(param_1 + 0x28a) == '\0') {
      if (0 < *(short *)(param_1 + 0x27c)) goto LAB_004139cc;
      if (*(short *)(param_1 + 0x27c) < 0) goto LAB_00413a0c;
    }
  }
  if (*(char *)(param_1 + 0x28e) == '\0') {
    cVar7 = *(char *)(param_1 + 0x228);
  }
  else {
    cVar7 = '\0';
  }
  pfVar1 = (float *)(param_1 + 0x1d0);
  FUN_0041fa00((float)(int)cVar7 * 0.1,0x40000000);
  if (*(char *)(param_1 + 0x28e) == '\0') {
    cVar7 = *(char *)(param_1 + 0x22a);
  }
  else {
    cVar7 = '\0';
  }
  local_2c = (int)cVar7;
  if ((local_2c == 0) && (*(char *)(param_1 + 0x28a) == cVar7)) {
    if (*(short *)(param_1 + 0x288) != 0) {
      cVar7 = (0 < *(short *)(param_1 + 0x288)) * '\x02' + -1;
    }
    local_2c = (int)cVar7;
  }
  if ((*(byte *)(*(int *)(param_1 + 0x70) + 0x178) & 1) == 0) {
    fVar5 = (float)local_2c * 0.1;
LAB_00413bd7:
    FUN_0041fa00(fVar5,0x3fc00000);
  }
  else if (0.0 <= *(float *)(param_1 + 0x10) - 90.0) {
    if ((0.0 < *(float *)(param_1 + 0x10) - 120.0) || (-0.1 < *(float *)(param_1 + 0x1d4))) {
      if (*(char *)(param_1 + 0x28e) == '\0') {
        if (*(char *)(param_1 + 0x22c) != '\0') {
          fVar5 = -0.1;
          goto LAB_00413bd7;
        }
        if (*(char *)(param_1 + 0x28e) != '\0') goto LAB_00413b60;
        cVar7 = *(char *)(param_1 + 0x22a);
      }
      else {
LAB_00413b60:
        cVar7 = '\0';
      }
      local_24 = (int)cVar7;
      if ((local_24 == 0) && (*(char *)(param_1 + 0x28a) == cVar7)) {
        if (*(short *)(param_1 + 0x288) != 0) {
          cVar7 = (0 < *(short *)(param_1 + 0x288)) * '\x02' + -1;
        }
        local_24 = (int)cVar7;
      }
      fVar5 = (float)local_24 * 0.1;
      goto LAB_00413bd7;
    }
    *(float *)(param_1 + 0x1d4) = *(float *)(param_1 + 0x1d4) * 0.4;
  }
  else {
    *(float *)(param_1 + 0x1d4) = *(float *)(param_1 + 0x1d4) + 0.6;
  }
  pfVar9 = (float *)(param_1 + 0x1d4);
  *pfVar9 = *pfVar9 + 0.001;
  if (((*(byte *)(*(int *)(param_1 + 0x70) + 0x178) & 1) == 0) ||
     (0.0 <= ((float)(int)*(short *)(param_1 + 0x3d6) + *(float *)(param_1 + 0x10)) -
             (float)(int)*(short *)(param_1 + 0x3da) * 1.5)) {
LAB_00413cba:
    FUN_0041c080();
  }
  else {
    if ((*(char *)(param_1 + 0x28e) == '\0') && (*(char *)(param_1 + 0x22c) != '\0')) {
      FUN_00410000(0x3f800000);
      FUN_00410140(0x3f800000);
      FUN_0041bf70();
      *(undefined1 *)(param_1 + 0x551) = 1;
      *(undefined1 *)(param_1 + 0x552) = 0;
      (**(code **)(**(int **)(*(int *)(param_1 + 0x70) + 0x170) + 0x10))(0,1);
      FUN_004125b0();
      return;
    }
    if (*(char *)(param_1 + 0x1e8) != '\f') goto LAB_00413cba;
    FUN_0041c050();
  }
  *pfVar1 = *pfVar1 * 0.97;
  *(float *)(param_1 + 0x1d4) = *(float *)(param_1 + 0x1d4) * 0.97;
  if ((*(char *)(param_1 + 0x28e) == '\0') && (*(char *)(param_1 + 0x228) != '\0')) {
    if (*(char *)(param_1 + 0x1e8) == '\f') {
      uVar11 = 0;
      goto LAB_00413d65;
    }
    if ((*(char *)(param_1 + 0x1e8) != '\r') ||
       (*(int *)(param_1 + 0x200) != *(int *)(param_1 + 0x204))) {
      FUN_0040e840(param_1,1,0);
      FUN_00496f90();
    }
  }
  else {
    cVar7 = *(char *)(param_1 + 0x1e8);
    if (cVar7 == '\v') {
      uVar11 = 0;
    }
    else {
      if ((cVar7 == '\r') && (*(int *)(param_1 + 0x200) == *(int *)(param_1 + 0x204)))
      goto LAB_00413d6b;
      if (cVar7 != '\f') {
        *(undefined1 *)(param_1 + 0x551) = 1;
      }
      uVar11 = 1;
    }
LAB_00413d65:
    FUN_0040e840(param_1,uVar11,0);
  }
LAB_00413d6b:
  if ((((*(char *)(param_1 + 0x28e) == '\0') &&
       (*(char *)(param_1 + 0x22e) != *(char *)(param_1 + 0x22f))) ||
      (((*(byte *)(*(int *)(param_1 + 0x70) + 0x178) & 1) == 0 &&
       (((*(char *)(param_1 + 0x28e) == '\0' &&
         (*(char *)(param_1 + 0x22c) != *(char *)(param_1 + 0x22d))) &&
        (*(char *)(param_1 + 0x22c) != '\0')))))) && (*(uint *)(param_1 + 0xec0) < 0x33)) {
    FUN_004086f0("HERO_WATER_ATTACK",0x3f800000);
    *(undefined4 *)(param_1 + 0xec0) = 100;
  }
  if (*(int *)(param_1 + 0xec0) != 0) {
    piVar4 = *(int **)(*(int *)(param_1 + 0x70) + 0x170);
    (**(code **)(*piVar4 + 0x10))((float)piVar4[0x1d] - 20.0,0);
    *(int *)(param_1 + 0xec0) = *(int *)(param_1 + 0xec0) + -1;
    fVar5 = (float)*(int *)(param_1 + 0xec0);
    if (*(int *)(param_1 + 0xec0) < 0) {
      fVar5 = fVar5 + 4.2949673e+09;
    }
    fVar5 = fVar5 / 100.0;
    fVar10 = (float10)FUN_005dedd0();
    fVar2 = (float)fVar10;
    if ((*(char *)(param_1 + 0x1e8) == '\f') || (*(char *)(param_1 + 0x1e8) == '\r')) {
      *(float *)(param_1 + 0x208) = 1.0 - fVar2 * 0.25 * fVar5;
      FUN_004015e0(param_1 + 0x1c0,param_1 + 0x1c8,*(undefined1 *)(param_1 + 0x214));
      *(float *)(param_1 + 0x20c) = fVar2 * 0.5 * fVar5 + 1.0;
      FUN_004015e0(param_1 + 0x1c0,param_1 + 0x1c8,*(undefined1 *)(param_1 + 0x214));
    }
    else {
      FUN_00410040(fVar2 * 0.5 * fVar5 + 1.0);
      FUN_00410080(1.0 - fVar2 * 0.25 * fVar5);
    }
  }
  if (100U - *(int *)(param_1 + 0xec0) < 0x32) {
    FUN_00410140(0x3e99999a);
    if ((*(char *)(param_1 + 0x28e) == '\0') && (*(char *)(param_1 + 0x228) != '\0')) {
      if (*(char *)(param_1 + 0x28e) == '\0') {
        cVar7 = *(char *)(param_1 + 0x228);
      }
      else {
        cVar7 = '\0';
      }
      *pfVar1 = (float)(int)cVar7 * 0.3 + *pfVar1;
      if ((*(char *)(param_1 + 0x28e) == '\0') && ('\0' < *(char *)(param_1 + 0x228))) {
        *(undefined4 *)(param_1 + 0x1088) = 0;
      }
      else {
        *(undefined4 *)(param_1 + 0x1088) = 0x43340000;
      }
    }
    else {
      if ((local_2c == 0) && (*(char *)(param_1 + 0x1e8) != '\v')) {
        fVar5 = -0.3;
      }
      else {
        fVar5 = (float)local_2c * 0.3;
      }
      *pfVar9 = fVar5 + *pfVar9;
      if (local_2c == 0) {
        if (*(char *)(param_1 + 0x1e8) != '\v') {
          *(undefined4 *)(param_1 + 0x1088) = 0x42b40000;
          goto LAB_00414056;
        }
      }
      else if (local_2c < 0) {
        *(undefined4 *)(param_1 + 0x1088) = 0x42b40000;
        goto LAB_00414056;
      }
      *(undefined4 *)(param_1 + 0x1088) = 0x43870000;
    }
  }
  else {
    *(undefined4 *)(param_1 + 0x1088) = 0;
    FUN_00410140(0x3f800000);
  }
LAB_00414056:
  if (*(char *)(param_1 + 0x1e8) == '\f') {
    FUN_00496c80();
  }
  else if ((*(int *)(DAT_0062f224 + 0x4b4) != 0) && (*(int **)(param_1 + 0x1080) != (int *)0x0)) {
    (**(code **)(**(int **)(param_1 + 0x1080) + 4))();
    *(undefined4 *)(param_1 + 0x1080) = 0;
  }
  if ((*(char *)(param_1 + 0x1e8) == '\f') || (*(char *)(param_1 + 0x1e8) == '\r')) {
    *(undefined4 *)(param_1 + 0x1098) = 1;
    if (local_2c == 0) {
      iVar8 = 0;
    }
    else {
      iVar8 = (uint)(0 < local_2c) * 2 + -1;
    }
    *(int *)(param_1 + 0x1094) = iVar8;
  }
  else {
    *(undefined4 *)(param_1 + 0x1094) = 0;
  }
  *(uint *)(param_1 + 0x1090) = (uint)(*(int *)(param_1 + 0x534) == 0) * 2 + -1;
  return;
}

